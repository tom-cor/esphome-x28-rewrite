#include "x28_button.h"
#include "esphome/core/log.h"

namespace esphome {
namespace x28 {

static const char *const TAG = "x28.button";

void X28PanicButton::setup() {
  this->mpx_controller_ = MPXController::get_controller();
}

void X28PanicButton::press_action() {
  ESP_LOGI(TAG, "Panic button pressed!");
  this->mpx_controller_->send_panic();
}

}  // namespace x28
}  // namespace esphome
