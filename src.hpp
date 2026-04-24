// Implementation for ACMOJ Problem 2994 - Memo
// The OJ will include this header and provide main/driver.

#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <string>

// The judge includes its own driver with the same event definitions.
// For local build, include the provided event header path if available.
#ifdef __has_include
#  if __has_include("event.h")
#    include "event.h"
#  elif __has_include("/workspace/data/122/memo/event.h")
#    include "/workspace/data/122/memo/event.h"
#  endif
#else
#  include "event.h"
#endif

// Implement CustomNotifyLateEvent::GetNotification per instructions in event.h
inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  // 1) Call NotifyLateEvent::GetNotification(n)
  std::string base = NotifyLateEvent::GetNotification(n);
  // 2) Call generator_ to get custom suffix
  std::string extra = generator_(n);
  // 3) Concatenate
  return base + extra;
}

class Memo {
 public:
  Memo() = delete;

  // Simulate hours 1..duration
  explicit Memo(int duration) : duration_(duration), current_hour_(0) {
    if (duration_ < 0) duration_ = 0;
  }

  ~Memo() = default;

  // Add an event (non-owning pointer per problem statement/tests)
  void AddEvent(const Event* event) {
    if (!event) return;
    events_.push_back(event);
  }

  // Advance one hour and emit notifications to std::cout
  void Tick() {
    if (current_hour_ >= duration_) return;  // beyond simulated window
    ++current_hour_;

    for (const Event* ev : events_) {
      if (!ev) continue;

      const int deadline = ev->GetDeadline();
      const bool done = ev->IsComplete();

      // At time t = current_hour_
      // Rules inferred from event.h for notifications timing:
      // - For NormalEvent: notify exactly once when t == deadline and not complete.
      // - For NotifyBeforeEvent: notify at t == deadline - notify_time (n=0) if not complete,
      //   and at t == deadline (n=1) if not complete.
      // - For NotifyLateEvent: notify at t == deadline (n=0) if not complete,
      //   and at times t == deadline + k*frequency for k>=1 while not complete,
      //   each time with n = k.

      // Pre-deadline early notice for NotifyBeforeEvent
      if (!done) {
        auto nbe = dynamic_cast<const NotifyBeforeEvent*>(ev);
        if (nbe) {
          if (current_hour_ == deadline - nbe->GetNotifyTime()) {
            std::cout << nbe->GetNotification(0) << std::endl;
          }
        }
      }

      // Deadline notifications for all types if not complete
      if (!done && current_hour_ == deadline) {
        // Determine type to choose appropriate n
        if (dynamic_cast<const NotifyBeforeEvent*>(ev)) {
          std::cout << ev->GetNotification(1) << std::endl;
        } else if (dynamic_cast<const NotifyLateEvent*>(ev)) {
          std::cout << ev->GetNotification(0) << std::endl;
        } else {
          // NormalEvent
          std::cout << ev->GetNotification(0) << std::endl;
        }
      }

      // Late notifications for NotifyLateEvent
      if (!done) {
        auto nle = dynamic_cast<const NotifyLateEvent*>(ev);
        if (nle && current_hour_ > deadline) {
          int freq = nle->GetFrequency();
          if (freq > 0) {
            int delta = current_hour_ - deadline;
            if (delta % freq == 0) {
              int n = delta / freq;  // n >= 1
              if (n >= 1) {
                std::cout << nle->GetNotification(n) << std::endl;
              }
            }
          }
        }
      }
    }
  }

 private:
  int duration_;
  int current_hour_;
  std::vector<const Event*> events_;
};

#endif // SRC_HPP
