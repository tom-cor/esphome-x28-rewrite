#pragma once

#include "esphome/core/component.h"
#include "mpx_controller.h"

namespace esphome {
namespace x28 {

class X28Component : public Component {
 public:
  void setup() override;
  void loop() override;
  float get_setup_priority() const override { return setup_priority::LATE; }

 private:
  MPXController *mpx_controller_{nullptr};
};

}  // namespace x28
}  // namespace esphome
