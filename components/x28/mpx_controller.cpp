#include "mpx_controller.h"
#include "esphome/core/log.h"
#include "x28_switch.h"
#include <Arduino.h>

namespace esphome {
namespace x28 {

static const char *const TAG = "x28.mpx";

volatile char available = 0;
uint16_t recbuf = 0;
char curbit = 0;

uint16_t KEYBOARD_CODES[] = {
    0x0000, 0x8013, 0x8025, 0x0036,
    0x8046, 0x0055, 0x0063, 0x8070,
    0x8089, 0x009A, 0x00AC, 0x80BF,
    0x00CF, 0x80DC, 0x80EA, 0x00F9,
    0x00AC, 0x810A, 0x80BF, 0x813C,
    0x00F9, 0x0119, 0x80EA, 0x012F,
    0x8169
};

static MPXController *mpx_controller = nullptr;

void MPXController::change_activada(bool activada) {
  this->is_activada_ = activada;
  if (this->switch_activada_ != nullptr) {
    if (activada)
      this->switch_activada_->turn_on();
    else
      this->switch_activada_->turn_off();
  }
}

void MPXController::change_estoy(bool estoy) {
  this->is_estoy_ = estoy;
  if (this->switch_estoy_ != nullptr) {
    if (estoy)
      this->switch_estoy_->turn_on();
    else
      this->switch_estoy_->turn_off();
  }
}

MPXController *MPXController::get_controller() {
  if (mpx_controller == nullptr) {
    mpx_controller = new MPXController();
    mpx_controller->setup();
  }
  return mpx_controller;
}

void MPXController::setup() {
  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, LOW);
  pinMode(INPUT_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(INPUT_PIN), isr, CHANGE);
}

void MPXController::tx(uint16_t payload) {
  noInterrupts();
  int ncts = IDLE * 5;
  while (ncts) {
    if (digitalRead(2) == 1)
      ncts = IDLE * 5;
    else
      ncts--;
  }

  // start bit
  digitalWrite(OUTPUT_PIN, 1);
  delayMicroseconds(BIT_TIME);

  for (int i = 0; i < 16; i++) {
    digitalWrite(OUTPUT_PIN, 0);
    if (!(payload & (unsigned int) 0x8000)) {
      delayMicroseconds(BIT_TIME);
      digitalWrite(OUTPUT_PIN, 1);
      delayMicroseconds(2 * BIT_TIME);
    } else {
      delayMicroseconds(2 * BIT_TIME);
      digitalWrite(OUTPUT_PIN, 1);
      delayMicroseconds(BIT_TIME);
    }
    payload = payload << 1;
  }
  digitalWrite(OUTPUT_PIN, 0);
  delayMicroseconds(1000);
  interrupts();
}

void MPXController::handle() {
  if (available) {
    available = 0;

    MPX_packet packet;
    packet.word = recbuf;
    available = 0;
    char direction[2] = "<";

    if (is_keyboard_code(packet.word))
      direction[0] = '>';

    ESP_LOGD(TAG, "[%010lu]: %s 0x%04X - %1x %2x %3x %2x", millis(), direction, packet.word, packet.parity,
             packet.id, packet.data, packet.checksum);
    switch (packet.word) {
      case 0x49c1:
        change_activada(true);
        break;
      case 0xc92b:
        change_activada(false);
        break;
      case 0x4be8:
        change_estoy(true);
        break;
      case 0xcbae:
        change_estoy(false);
        break;

      default:
        break;
    }
  }
}

void MPXController::toggle_estoy() {
  ESP_LOGD(TAG, "toggling estoy");
  this->tx(0x80DC);
}

void MPXController::activar(bool activada) {
  ESP_LOGD(TAG, "changing activada to %d", activada);
  if (activada) {
    this->tx(KEYBOARD_CODES[1]);
    delay(100);
    this->tx(KEYBOARD_CODES[2]);
    delay(100);
    this->tx(KEYBOARD_CODES[5]);
    delay(100);
    this->tx(KEYBOARD_CODES[4]);
  } else {
    this->tx(KEYBOARD_CODES[1]);
    delay(100);
    this->tx(KEYBOARD_CODES[2]);
    delay(100);
    this->tx(KEYBOARD_CODES[5]);
    delay(100);
    this->tx(KEYBOARD_CODES[1]);
  }
}

void MPXController::send_panic() {
  ESP_LOGD(TAG, "sending panic");
  change_activada(true);
  delay(500);
  this->tx(0x012F);
}

static void IRAM_ATTR isr() {
  static unsigned long prev_micros = 0;
  unsigned long curr_micros = micros();
  unsigned long length = curr_micros - prev_micros;

  if (!available && digitalRead(INPUT_PIN) == 1) {
    if (length > IDLE) {
      recbuf = 0;
      curbit = 0;
    } else {
      recbuf = recbuf << 1;
      if (length > ZERO)
        recbuf |= 1;

      if (++curbit == 16)
        available = 1;
    }
  }

  prev_micros = curr_micros;
}

char is_keyboard_code(uint16_t code) {
  for (size_t i = 0; i < sizeof(KEYBOARD_CODES) / 2; i++) {
    if (KEYBOARD_CODES[i] == code)
      return true;
  }
  return false;
}

}  // namespace x28
}  // namespace esphome
