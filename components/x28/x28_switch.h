#pragma once

#include "esphome/core/component.h"
#include "esphome/components/switch/switch.h"
#include "mpx_controller.h"

namespace esphome {
namespace x28 {

class X28ActivadaSwitch : public switch_::Switch, public Component {
 public:
  void setup() override;
  void write_state(bool state) override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 private:
  MPXController *mpx_controller_{nullptr};
};

class X28EstoySwitch : public switch_::Switch, public Component {
 public:
  void setup() override;
  void write_state(bool state) override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 private:
  MPXController *mpx_controller_{nullptr};
};

}  // namespace x28
}  // namespace esphome
