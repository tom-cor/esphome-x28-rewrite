import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import switch
from esphome.const import CONF_ID, CONF_TYPE
from . import x28_ns

DEPENDENCIES = ["x28"]

X28ActivadaSwitch = x28_ns.class_("X28ActivadaSwitch", switch.Switch, cg.Component)
X28EstoySwitch = x28_ns.class_("X28EstoySwitch", switch.Switch, cg.Component)

TYPE_ACTIVADA = "activada"
TYPE_ESTOY = "estoy"

CONFIG_SCHEMA = cv.typed_schema(
    {
        TYPE_ACTIVADA: switch.switch_schema(X28ActivadaSwitch).extend(cv.COMPONENT_SCHEMA),
        TYPE_ESTOY: switch.switch_schema(X28EstoySwitch).extend(cv.COMPONENT_SCHEMA),
    }
)


async def to_code(config):
    var = await switch.new_switch(config)
    await cg.register_component(var, config)
