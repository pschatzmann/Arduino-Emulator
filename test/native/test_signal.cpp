// Stopping a program with a signal must be possible after clients have been
// deleted: the handler ends the process with the exit code 0.
#include <csignal>
#include <cstring>
#include <memory>
#include <vector>

#include "Arduino.h"
#include "Ethernet.h"

int main() {
  EthernetClient active;
  EthernetClient copy = active;
  {
    std::vector<std::unique_ptr<EthernetClient>> clients;
    for (int j = 0; j < 100; j++) {
      clients.emplace_back(new EthernetClient());
    }
  }
  // overwrite the released memory
  std::vector<std::unique_ptr<char[]>> memory;
  for (int j = 0; j < 200; j++) {
    memory.emplace_back(new char[sizeof(EthernetClient)]);
    memset(memory.back().get(), 0xFF, sizeof(EthernetClient));
  }
  raise(SIGTERM);
  delay(5000);
  return 1;  // the signal was not processed
}
