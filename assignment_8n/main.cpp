/**
 * @file   main.cpp
 * @author Ken Henry Andersen
 * @brief  RTOS Thread and priority example.
 *
 * In this example, two threads are started from main() and configured:
 *   a) to have same priority
 *   b) to run the same thread function
 *   c) to toggle different LEDs
 *
 * By enabling macro DEMAND_CPU_100_PERCENT, both threads will demand the CPU
 * 100%, but still, both LEDs will be toggled due to RTOS round-robin
 * scheduling. By enabling macro DIFFERENT_THREAD_PRIORITY, the thread will get
 * different priority, one High, the other Low, causing only one LED to toggle.
 * After 10 seconds their priority is swapped causing other Led to toggle.
 * After another 10 seconds both thread get same priority.
 */

#include "mbed.h"

#define WAIT_TIME_MS 500ms
#define DEMAND_CPU_100_PERCENT 0    // Set 1 to enable this functionality
#define DIFFERENT_THREAD_PRIORITY 0 // Set 1 to enable this functionality

void blinker(DigitalOut *led) {
  while (true) {
    led->write(!led->read());
#if defined(DEMAND_CPU_100_PERCENT) && (DEMAND_CPU_100_PERCENT == 1)
    printf("%s uses CPU 100%%\n", ThisThread::get_name());
    // Demand CPU 100%
    for (volatile uint32_t i = 0; i < SystemCoreClock / 30; i++) {
    }
#else
    ThisThread::sleep_for(WAIT_TIME_MS);
#endif
  }
}

int main() {
  // Use keyword static to move object away from main thread stack
  // to memory for global and static variables (bss)
  static DigitalOut led1(LED1);
  static DigitalOut led3(LED3);

  // For testing priority, give main thread highest priority
  osThreadSetPriority(osThreadGetId(), osPriorityRealtime);

  // Create threads
  Thread led1_thread(osPriorityNormal, OS_STACK_SIZE, nullptr, "LED1 thread");
  Thread led3_thread(osPriorityNormal, OS_STACK_SIZE, nullptr, "LED3 thread");

  // Start threads, both running the same thread function,
  // but will operate on different LEDs since passed
  // pointers to different DigitalOut objects
  led1_thread.start(callback(blinker, &led1));
  led3_thread.start(callback(blinker, &led3));

#if defined(DIFFERENT_THREAD_PRIORITY) && (DIFFERENT_THREAD_PRIORITY == 1)
  // Set different thread priorities
  ThisThread::sleep_for(10s);
  printf("\n%s gets osPriorityLow\n", led1_thread.get_name());
  led1_thread.set_priority(osPriorityLow);
  printf("%s gets osPriorityHigh\n", led3_thread.get_name());
  led3_thread.set_priority(osPriorityHigh);

  ThisThread::sleep_for(10s);
  printf("\n%s gets osPriorityHigh\n", led1_thread.get_name());
  led1_thread.set_priority(osPriorityHigh);
  printf("%s gets osPriorityLow\n", led3_thread.get_name());
  led3_thread.set_priority(osPriorityLow);

  ThisThread::sleep_for(10s);
  printf("\n%s gets osPriorityNormal\n", led1_thread.get_name());
  led1_thread.set_priority(osPriorityNormal);
  printf("%s gets osPriorityNormal\n", led3_thread.get_name());
  led3_thread.set_priority(osPriorityNormal);
#endif

  while (true) {
    // This thread will wait here for below threads to terminate
    led1_thread.join();
    led3_thread.join();

    printf("Should not end up here!\n");
    ThisThread::sleep_for(WAIT_TIME_MS);
  }
}