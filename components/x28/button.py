import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import button
from esphome.const import CONF_ID
from . import x28_ns

DEPENDENCIES = ["x28"]

X28PanicButton = x28_ns.class_("X28PanicButton", button.Button, cg.Component)

CONFIG_SCHEMA = button.button_schema(X28PanicButton).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = await button.new_button(config)
    await cg.register_component(var, config)
