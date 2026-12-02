#pragma once
#include "Common/AudioEventInfo.h"
#include "Common/BitFlags11.h"
class Xfer;
// SIZE D0: alloc274DD4; constructors433390/433762 call AudioEventInfo,
// construct BitFlags<11> atC4, clear original-name stringC8 and store argCC.
// Table83CB1C has destructor4334BB and audio-name getter4333FE. The latter
// calls4331B3, selecting C8 when override bit0 is set, otherwise base name8.
// Thus old Rva004333C0/Rva004EC166/Rva000B56F0Object are this class.
// name: donor(ZH), independently named xferNoName4331C6 and WB BF0260.
class DynamicAudioEventInfo : public AudioEventInfo {
public:
    DynamicAudioEventInfo(int context);
    DynamicAudioEventInfo(const AudioEventInfo &,int context);
    virtual ~DynamicAudioEventInfo();
    virtual const AsciiString &getAudioName() const;
    const AsciiString &getOriginalName() const;   // the override's original name when bit 0 is set, else the base name
    void overrideAudioName(const AsciiString &);
    void overrideLoopFlag(bool);
    void overrideVolume(float);
    void overrideMinVolume(float);
    void overrideMinRange(float);
    void overrideMaxRange(float);
    void overridePriority(AudioPriority);
    void xferNoName(Xfer *);
    BitFlags<11> m_overriddenFields;
    AsciiString m_originalName;
    int m_context;
};
typedef char DynamicAudioEventInfoSize[sizeof(DynamicAudioEventInfo)==0xD0?1:-1];

// Counted handle to a dynamic event info: one pointer, the same four-byte handle shape as every other counted
// reference (the copy, clear and setter bodies are shared). GameClient::xfer keeps the events it saves and
// restores in a vector of them.
class DynamicAudioEventInfoRef {
public:
    DynamicAudioEventInfoRef() : m_info(0) {}
    DynamicAudioEventInfoRef(const DynamicAudioEventInfoRef &other) : m_info(other.m_info) { if (m_info) m_info->Add_Ref(); }
    ~DynamicAudioEventInfoRef() { if (m_info) m_info->Release_Ref(); }
    void clear() { if (m_info) m_info->Release_Ref(); m_info = 0; }
    void set(DynamicAudioEventInfo *info)
    {
        if (info != m_info)
        {
            clear();
            m_info = info;
            if (info)
                info->Add_Ref();
        }
    }
    DynamicAudioEventInfo *get() const { return m_info; }
private:
    DynamicAudioEventInfo *m_info;
};
