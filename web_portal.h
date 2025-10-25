#include "esphome.h"
#include "esphome/core/hal.h"

using namespace esphome;

class WebPortal : public Component {
 public:
  void setup() override;
  void loop() override;

  void handle_client();  // Обработка запросов
};
