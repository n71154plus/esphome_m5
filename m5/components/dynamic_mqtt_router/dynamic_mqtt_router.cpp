#include "dynamic_mqtt_router.h"

#include "esphome/components/json/json_util.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome {
namespace dynamic_mqtt_router {

static const char *const TAG = "dynamic_mqtt_router";

void DynamicMqttRouter::add_channel(const std::string &name, select::Select *mode_select, text::Text *target_text,
                                    sensor::Sensor *brightness_sensor, text_sensor::TextSensor *state_sensor) {
  Channel channel;
  channel.name = name;
  channel.mode_select = mode_select;
  channel.target_text = target_text;
  channel.brightness_sensor = brightness_sensor;
  channel.state_sensor = state_sensor;
  this->channels_.push_back(channel);
}

void DynamicMqttRouter::setup() {
  if (this->mqtt_client_ == nullptr) {
    ESP_LOGE(TAG, "mqtt_id is not configured, dynamic router is disabled");
    this->mark_failed();
    return;
  }

  for (auto &channel : this->channels_) {
    if (channel.mode_select != nullptr) {
      channel.mode_select->add_on_state_callback([this](size_t) { this->needs_refresh_ = true; });
    }
    if (channel.target_text != nullptr) {
      channel.target_text->add_on_state_callback([this](const std::string &) { this->needs_refresh_ = true; });
    }
  }

  this->needs_refresh_ = true;
}

void DynamicMqttRouter::loop() {
  if (this->is_failed()) {
    return;
  }

  if (this->needs_refresh_) {
    this->refresh_subscriptions_();
    this->needs_refresh_ = false;
  }

  const uint32_t now = millis();
  if (now - this->last_periodic_refresh_ms_ > 5000) {
    this->last_periodic_refresh_ms_ = now;
    this->refresh_subscriptions_();
  }
}

void DynamicMqttRouter::dump_config() {
  ESP_LOGCONFIG(TAG, "Dynamic MQTT Router:");
  ESP_LOGCONFIG(TAG, "  QoS: %u", this->qos_);
  ESP_LOGCONFIG(TAG, "  Channels: %u", static_cast<unsigned>(this->channels_.size()));
  for (const auto &channel : this->channels_) {
    const bool mqtt_mode = this->is_channel_mqtt_enabled_(channel);
    const std::string topic = this->get_channel_topic_(channel);
    ESP_LOGCONFIG(TAG, "  - %s: mode=%s target=%s", channel.name.c_str(), mqtt_mode ? "MQTT" : "HA_SERVICE",
                  topic.empty() ? "(empty)" : topic.c_str());
  }
}

bool DynamicMqttRouter::is_channel_mqtt_enabled_(const Channel &channel) const {
  if (channel.mode_select == nullptr) {
    return false;
  }
  const auto option = channel.mode_select->current_option();
  return !option.empty() && option == "MQTT";
}

std::string DynamicMqttRouter::get_channel_topic_(const Channel &channel) const {
  if (channel.target_text == nullptr) {
    return "";
  }
  return trim_copy_(channel.target_text->state);
}

std::set<std::string> DynamicMqttRouter::collect_desired_topics_() const {
  std::set<std::string> desired_topics;
  for (const auto &channel : this->channels_) {
    if (!this->is_channel_mqtt_enabled_(channel)) {
      continue;
    }
    const std::string topic = this->get_channel_topic_(channel);
    if (!topic.empty()) {
      desired_topics.insert(topic);
    }
  }
  return desired_topics;
}

void DynamicMqttRouter::refresh_subscriptions_() {
  if (this->mqtt_client_ == nullptr) {
    return;
  }

  const auto desired_topics = this->collect_desired_topics_();

  for (auto it = this->subscribed_topics_.begin(); it != this->subscribed_topics_.end();) {
    const std::string &topic = *it;
    if (desired_topics.count(topic) != 0) {
      ++it;
      continue;
    }
    ESP_LOGI(TAG, "Unsubscribe topic: %s", topic.c_str());
    this->mqtt_client_->unsubscribe(topic);
    it = this->subscribed_topics_.erase(it);
  }

  for (const auto &topic : desired_topics) {
    if (this->subscribed_topics_.count(topic) != 0) {
      continue;
    }
    ESP_LOGI(TAG, "Subscribe topic: %s", topic.c_str());
    this->mqtt_client_->subscribe(
        topic,
        [this](const std::string &message_topic, const std::string &payload) {
          this->process_message_(message_topic, payload);
        },
        this->qos_);
    this->subscribed_topics_.insert(topic);
  }
}

void DynamicMqttRouter::process_message_(const std::string &topic, const std::string &payload) {
  bool has_matching_channel = false;
  for (const auto &channel : this->channels_) {
    if (!this->is_channel_mqtt_enabled_(channel)) {
      continue;
    }
    if (this->get_channel_topic_(channel) == topic) {
      has_matching_channel = true;
      break;
    }
  }

  if (!has_matching_channel) {
    return;
  }

  auto json_doc = json::parse_json(payload);
  if (json_doc.isNull()) {
    ESP_LOGD(TAG, "Ignore non-JSON payload from topic %s", topic.c_str());
    return;
  }

  auto brightness_value = json_doc["brightness"];
  const bool has_brightness = !brightness_value.isNull();
  int brightness = 0;
  if (has_brightness) {
    brightness = brightness_value.as<int>();
  }

  auto state_value = json_doc["state"];
  const bool has_state = !state_value.isNull();
  std::string state;
  if (has_state) {
    if (state_value.is<const char *>()) {
      state = state_value.as<const char *>();
    } else {
      state = state_value.as<std::string>();
    }
  }

  for (const auto &channel : this->channels_) {
    if (!this->is_channel_mqtt_enabled_(channel)) {
      continue;
    }
    if (this->get_channel_topic_(channel) != topic) {
      continue;
    }
    if (has_brightness && channel.brightness_sensor != nullptr) {
      channel.brightness_sensor->publish_state(brightness);
    }
    if (has_state && channel.state_sensor != nullptr) {
      channel.state_sensor->publish_state(state);
    }
  }
}

std::string DynamicMqttRouter::trim_copy_(const std::string &value) {
  const size_t start = value.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) {
    return "";
  }
  const size_t end = value.find_last_not_of(" \t\r\n");
  return value.substr(start, end - start + 1);
}

}  // namespace dynamic_mqtt_router
}  // namespace esphome
