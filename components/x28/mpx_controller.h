#pragma once

#include "esphome/core/component.h"

namespace esphome {
namespace x28 {

#define BIT_TIME (6000 / 3)
#define IDLE (5000)
#define ZERO (2000)

#define INPUT_PIN 22
#define OUTPUT_PIN 23

static void IRAM_ATTR isr();

extern volatile char available;
extern uint16_t recbuf;
extern char curbit;

extern uint16_t KEYBOARD_CODES[];

typedef union {
  struct {
    unsigned parity : 1;
    unsigned id : 3;
    unsigned data : 8;
    unsigned checksum : 4;
  };
  uint16_t word;
} MPX_packet;

class MPXController;
class X28ActivadaSwitch;
class X28EstoySwitch;

class MPXController {
 private:
  X28ActivadaSwitch *switch_activada_{nullptr};
  X28EstoySwitch *switch_estoy_{nullptr};
  bool is_activada_{false};
  bool is_estoy_{false};
  
  void change_activada(bool activada);
  void change_estoy(bool estoy);

 public:
  static MPXController *get_controller();
  void setup();
  void tx(uint16_t payload);
  void handle();
  void set_switch_estoy(X28EstoySwitch *estoy) { this->switch_estoy_ = estoy; }
  void set_switch_activada(X28ActivadaSwitch *activada) { this->switch_activada_ = activada; }
  bool get_is_estoy() { return this->is_estoy_; }
  bool get_is_activada() { return this->is_activada_; }
  void toggle_estoy();
  void activar(bool activada);
  void send_panic();
};

char is_keyboard_code(uint16_t code);

}  // namespace x28
}  // namespace esphome
