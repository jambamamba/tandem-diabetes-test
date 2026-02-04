#include "app.h"
#include "logstore.h"
#include "platform.h"

int main(void) {
  app_init();

  for (int i = 0; i < 100; ++i) {
    app_step();
    platform_sleep_ms(100);
  }

  logstore_flush();
  return 0;
}
