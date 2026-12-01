// FPUControl.h: Zero Hour's header for setFPMode.
// Target facts: setFPMode is the 37-byte global 0x00040EA9 (?setFPMode@@YAXXZ, the ledger's accepted name) that loads
// the x87 control word; GameLogic::init 0x00243EE7, reset 0x002442A4 and startNewGame_OpenLoadScreen 0x00244CB0
// call it directly, FPModeScope's constructor 0x0004224C through GameLogic::enterFPMode 0x000421FD.
#pragma once
#ifndef BFME2_FPUCONTROL_H
#define BFME2_FPUCONTROL_H

/**
  * setFPMode sets the FPU internal precision and rounding mode.  As DirectX is not guaranteed to
  * leave the FPU in a good state, we must call this at the start of GameLogic::update() and
  * anywhere that touches DirectX inside GameLogic loops (LoadScreen).
  */
void setFPMode(void);

#endif
