#pragma once

#include "esphome/core/component.h"
#include "esphome/components/button/button.h"
#include "mpx_controller.h"

namespace esphome {
namespace x28 {

class X28PanicButton : public button::Button, public Component {
 public:
  void setup() override;
  void press_action() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 private:
  MPXController *mpx_controller_{nullptr};
};

}  // namespace x28
}  // namespace esphome
