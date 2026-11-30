// Draft layout of the build queue details movie clip's implementation object; only the facts the written rows prove.
#pragma once
#include <stddef.h>
namespace StrategicHUD {
namespace BuildQueueDetailsMovieClip {
#pragma pack(push,1) // draft layout policy; the offsets below are asserted
class Impl {
public:
  void OnBackButtonRollOver(const char *); // non-virtual
  void OnBackButtonRollOut(const char *);  // non-virtual

  unsigned char m_unk0x00[0x67]; // +0x00..+0x67: not typed
  bool m_backHover;              // +0x67: set while the pointer is over the back button
};
#pragma pack(pop)
typedef char Impl_off_m_backHover[(offsetof(Impl, m_backHover) == 0x67) ? 1 : -1];
}
}
