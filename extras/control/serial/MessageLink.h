// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The messages to a board at a serial port, one after another.

#ifndef LEDCUBE_EXTRAS_CONTROL_SERIAL_MESSAGELINK_H_
#define LEDCUBE_EXTRAS_CONTROL_SERIAL_MESSAGELINK_H_

#include <stdint.h>

#include <deque>
#include <optional>
#include <string>
#include <string_view>

namespace control {

// A message for the board: its line without an end, and whether somebody sent
// it, by the console or a control, rather than the panel asking for values.
struct Request {
  std::string line;
  bool typed;
};

// A request the board is done with: its answer without its line's end, or none
// where the board sent none in time.
struct Exchange {
  Request request;
  std::optional<std::string> answer;
};

/*
 * What goes over the line to a board, without the line itself: the bytes to
 * send are taken from it and those received handed to it, and the time is a
 * count of milliseconds, which may overflow.
 *
 * A request is sent once the one before is answered or given up after 1 s:
 * the board's port holds 63 bytes, which two lines would overrun while an
 * effect draws, or the action save writes the EEPROM, 0.7 s at most. The first
 * is sent 2 s after the port was opened, as that resets an Arduino, whose
 * bootloader reads the port first.
 *
 * An answer that names another message than the one sent is dropped, as it
 * came too late for its own. Of a line longer than the firmware reads one
 * character more than that is sent, which it answers as too long as well.
 */
class MessageLink {
 public:
  // A link through a port opened at `opened_at`.
  explicit MessageLink(uint32_t opened_at) : opened_at_{opened_at} {}

  // Sends `request` after those queued before, its line up to an LF in it.
  void Queue(Request request);

  // Whether no request is queued or waits for its answer.
  [[nodiscard]] bool IsIdle() const { return requests_.empty(); }

  // Takes `bytes` from the board; dropped where no request waits for them.
  void Receive(std::string_view bytes);

  // Returns the request that is done, once; none while it waits.
  std::optional<Exchange> TakeExchange(uint32_t now);

  // Returns the first request not done, without an answer, for a board that is
  // left; none once all are given up.
  std::optional<Exchange> GiveUp();

  // Returns the next line to send, with its LF; empty while none may be sent.
  std::string TakeBytes(uint32_t now);

 private:
  [[nodiscard]] bool HasStarted(uint32_t now);
  std::optional<std::string> TakeAnswer();
  Exchange TakeFirst();

  // The first is the one sent, while is_waiting_.
  std::deque<Request> requests_;
  std::string received_;
  uint32_t opened_at_;
  uint32_t sent_at_{0u};
  bool has_started_{false};
  bool is_waiting_{false};
  // Up to the end of the line, the rest of an answer that came too late.
  bool is_skipping_{false};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_SERIAL_MESSAGELINK_H_
