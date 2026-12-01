// Draft layout of the build queue details movie clip's implementation object; only the facts the written rows prove.
#pragma once
#include <stddef.h>
#include "Common/AsciiString.h"
namespace StrategicHUD {
namespace BuildQueueDetailsMovieClip {
#pragma pack(push,1) // draft layout policy; the offsets below are asserted
class Impl {
public:
  void OnBackButtonRollOver(const char *); // non-virtual
  void OnBackButtonRollOut(const char *);  // non-virtual

  class QueuedIconSlot;

  unsigned char m_unk0x00[0x04]; // +0x00..+0x03: not typed
  unsigned int m_level;          // +0x04: the movie level the slots' text keys name
  AsciiString m_name;            // +0x08: the movie's instance name the slots' text keys name
  unsigned char m_unk0x0C[0x5B]; // +0x0C..+0x66: not typed
  bool m_backHover;              // +0x67: set while the pointer is over the back button
};
#pragma pack(pop)
typedef char Impl_off_m_level[(offsetof(Impl, m_level) == 0x04) ? 1 : -1];
typedef char Impl_off_m_name[(offsetof(Impl, m_name) == 0x08) ? 1 : -1];
typedef char Impl_off_m_backHover[(offsetof(Impl, m_backHover) == 0x67) ? 1 : -1];
}
}
