#pragma once

#include <set>
#include <string>
#include <vector>

#include "esphome/components/mqtt/mqtt_client.h"
#include "esphome/components/select/select.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text/text.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/core/component.h"

namespace esphome {
namespace dynamic_mqtt_router {

class DynamicMqttRouter : public Component {
 public:
  struct Channel {
    std::string name;
    select::Select *mode_select{nullptr};
    text::Text *target_text{nullptr};
    sensor::Sensor *brightness_sensor{nullptr};
    text_sensor::TextSensor *state_sensor{nullptr};
  };

  void set_mqtt_client(mqtt::MQTTClientComponent *mqtt_client) { this->mqtt_client_ = mqtt_client; }
  void set_qos(uint8_t qos) { this->qos_ = qos; }
  void add_channel(const std::string &name, select::Select *mode_select, text::Text *target_text,
                   sensor::Sensor *brightness_sensor, text_sensor::TextSensor *state_sensor);

  void setup() override;
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_CONNECTION; }

 protected:
  bool is_channel_mqtt_enabled_(const Channel &channel) const;
  std::string get_channel_topic_(const Channel &channel) const;
  std::set<std::string> collect_desired_topics_() const;
  void refresh_subscriptions_();
  void process_message_(const std::string &topic, const std::string &payload);
  static std::string trim_copy_(const std::string &value);

  mqtt::MQTTClientComponent *mqtt_client_{nullptr};
  std::vector<Channel> channels_;
  std::set<std::string> subscribed_topics_;
  bool needs_refresh_{true};
  uint8_t qos_{0};
  uint32_t last_periodic_refresh_ms_{0};
};

}  // namespace dynamic_mqtt_router
}  // namespace esphome
