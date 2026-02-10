import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import mqtt, select, sensor, text as text_component, text_sensor
from esphome.const import CONF_ID, CONF_QOS

DEPENDENCIES = ["mqtt"]
AUTO_LOAD = ["json"]

dynamic_mqtt_router_ns = cg.esphome_ns.namespace("dynamic_mqtt_router")
DynamicMqttRouter = dynamic_mqtt_router_ns.class_("DynamicMqttRouter", cg.Component)

CONF_MQTT_ID = "mqtt_id"
CONF_CHANNELS = "channels"
CONF_NAME = "name"
CONF_MODE = "mode"
CONF_TARGET = "target"
CONF_BRIGHTNESS = "brightness"
CONF_STATE = "state"

CHANNEL_SCHEMA = cv.Schema(
    {
        cv.Required(CONF_NAME): cv.string_strict,
        cv.Required(CONF_MODE): cv.use_id(select.Select),
        cv.Required(CONF_TARGET): cv.use_id(text_component.Text),
        cv.Required(CONF_BRIGHTNESS): cv.use_id(sensor.Sensor),
        cv.Required(CONF_STATE): cv.use_id(text_sensor.TextSensor),
    }
)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(DynamicMqttRouter),
        cv.Required(CONF_MQTT_ID): cv.use_id(mqtt.MQTTClientComponent),
        cv.Optional(CONF_QOS, default=0): cv.int_range(min=0, max=2),
        cv.Required(CONF_CHANNELS): cv.All(cv.ensure_list(CHANNEL_SCHEMA), cv.Length(min=1)),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    mqtt_client = await cg.get_variable(config[CONF_MQTT_ID])
    cg.add(var.set_mqtt_client(mqtt_client))
    cg.add(var.set_qos(config[CONF_QOS]))

    for channel in config[CONF_CHANNELS]:
        mode = await cg.get_variable(channel[CONF_MODE])
        target = await cg.get_variable(channel[CONF_TARGET])
        brightness = await cg.get_variable(channel[CONF_BRIGHTNESS])
        state = await cg.get_variable(channel[CONF_STATE])
        cg.add(var.add_channel(channel[CONF_NAME], mode, target, brightness, state))
