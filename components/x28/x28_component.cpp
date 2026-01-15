#include "x28_component.h"
#include "esphome/core/log.h"

namespace esphome {
namespace x28 {

static const char *const TAG = "x28.component";

void X28Component::setup() {
  ESP_LOGCONFIG(TAG, "Setting up X28 component...");
  this->mpx_controller_ = MPXController::get_controller();
}

void X28Component::loop() {
  this->mpx_controller_->handle();
}

}  // namespace x28
}  // namespace esphome
