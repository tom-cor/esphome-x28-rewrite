#include "x28_switch.h"
#include "esphome/core/log.h"

namespace esphome {
namespace x28 {

static const char *const TAG = "x28.switch";

void X28ActivadaSwitch::setup() {
  this->mpx_controller_ = MPXController::get_controller();
  this->mpx_controller_->set_switch_activada(this);
}

void X28ActivadaSwitch::write_state(bool state) {
  if (state != this->mpx_controller_->get_is_activada())
    this->mpx_controller_->activar(state);
  this->publish_state(state);
}

void X28EstoySwitch::setup() {
  this->mpx_controller_ = MPXController::get_controller();
  this->mpx_controller_->set_switch_estoy(this);
}

void X28EstoySwitch::write_state(bool state) {
  if (state != this->mpx_controller_->get_is_estoy())
    this->mpx_controller_->toggle_estoy();
  this->publish_state(state);
}

}  // namespace x28
}  // namespace esphome
