// ============================================================================
//  kbd.h  -  YaesuTab  -  IU1OLR
//  Tastiera fisica M5Stack "Tab5 Keyboard" (I2C G0/G1) in modo HID, facoltativa.
//  Serve la libreria M5Unit-KEYBOARD: se non e' installata la tastiera viene
//  semplicemente esclusa e il resto compila lo stesso.
//
//  Tasti (tutte le pagine):  TAB pagina successiva (RADIO, LIVELLI, MENU RADIO)
//          F1 F2 F3 vanno diretti alle tre pagine     ESC chiude finestre / impostazioni
//          M impostazioni   L lingua   R ruota lo schermo   A rotazione automatica
//  RADIO:      SX/DX sintonia -/+ 1 passo   SU/GIU' -/+ 10 passi   S passo
//              INVIO, F oppure una cifra: tastierino frequenza
//  LIVELLI:    SU/GIU' scelta riga   SX/DX cambia il valore   INVIO accende/spegne
//  MENU RADIO: SU/GIU' scelta voce   PAG SU/GIU' scorre   SX/DX gruppo precedente/successivo
//              INVIO apre la voce; nella finestra: frecce cambiano, cifre digitano,
//              INVIO scrive sulla radio, ESC annulla
//  Tastierino frequenza: cifre, punto, BACKSPACE, INVIO, ESC
//  Tastiera a schermo (nome rete / password): si scrive direttamente
// ============================================================================
#pragma once

#if __has_include(<M5UnitUnifiedKEYBOARD.h>)
#define HAS_KBD 1
#include <M5UnitUnified.h>
#include <M5UnitUnifiedKEYBOARD.h>

static m5::unit::UnitUnified  kbUnits;
static m5::unit::UnitTab5Keyboard kbUnit;
static bool kbOk = false;
static uint8_t kbLastKey = 0;

static void kbdBegin() {
  Wire.end();
  Wire.begin(0, 1, kbUnit.component_config().clock);
  if (kbUnits.add(kbUnit, Wire) && kbUnits.begin()) {
    kbUnit.writeMode(m5::unit::tab5_keyboard::Mode::HID);
    kbOk = true;
  }
}

static void kbdKey(uint8_t kc, uint8_t mod) {
  char ch = m5::unit::tab5_keyboard::hidUsageToChar(kc, mod);
  if (txTarget) {
    if (kc == 0x2A) uiHandle(B_TXBS);
    else if (kc == 0x28) uiHandle(B_TXOK);
    else if (kc == 0x29) uiHandle(B_TXESC);
    else if (ch == ' ') uiHandle(B_TXSPACE);
    else if (ch > 32 && ch < 127) { txShift = false; uiHandle(B_TX + ch); }
    return;
  }
  if (kpOpen) {
    if (ch >= '0' && ch <= '9') uiHandle(B_KEY + (ch - '0'));
    else if (ch == '.' || ch == ',') uiHandle(B_KDOT);
    else if (kc == 0x2A) uiHandle(B_KBS);
    else if (kc == 0x28) uiHandle(B_KOK);
    else if (kc == 0x29) uiHandle(B_KESC);
    return;
  }
  // pagine e impostazioni
  if (kc >= 0x3A && kc <= 0x3C) { uiHandle(B_PAGE + kc - 0x3A); return; }          // F1 F2 F3
  if (kc == 0x2B) {                                                               // TAB
    if (uiMenu >= 0) uiHandle(B_TAB + (uiMenu + 1) % N_TABS);
    else if (!(uiPage == 2 && mnEdit >= 0)) uiHandle(B_PAGE + (uiPage + 1) % 3);
    return;
  }
  if (uiMenu >= 0) {
    if (kc == 0x29) uiHandle(B_CLOSE);
    else if (ch == 'm' || ch == 'M') uiHandle(B_CLOSE);
    else if (ch == 'l' || ch == 'L') uiHandle(B_LANG);
    return;
  }
  if (uiPage == 2) {                                   // MENU RADIO: la finestra aperta prende tutto
    if (mnEdit >= 0 || kc == 0x28 || (kc >= 0x4B && kc <= 0x52)) { mnKey(kc, ch); uiDirty = true; return; }
  } else if (uiPage == 1) {
    if (kc == 0x28 || (kc >= 0x4F && kc <= 0x52)) { lvKey(kc); return; }
  } else {
    switch (kc) {
      case 0x4F: uiHandle(B_TUP);  return;   // destra
      case 0x50: uiHandle(B_TDN);  return;   // sinistra
      case 0x52: uiHandle(B_TUP2); return;   // su
      case 0x51: uiHandle(B_TDN2); return;   // giu'
      case 0x28: uiHandle(B_KPAD); return;   // invio
    }
    if (ch >= '0' && ch <= '9') { uiHandle(B_KPAD); if (kpOpen) uiHandle(B_KEY + (ch - '0')); return; }
    if (ch == 's' || ch == 'S') { uiHandle(B_STEP); return; }
    if (ch == 'f' || ch == 'F') { uiHandle(B_KPAD); return; }
  }
  switch (ch) {
    case 'm': case 'M': uiHandle(B_MENU); break;
    case 'l': case 'L': uiHandle(B_LANG); break;
    case 'r': case 'R': uiHandle(B_ROT90); break;
    case 'a': case 'A': uiHandle(B_AUTOROT); break;
  }
}

static void kbdLoop() {
  if (!kbOk) return;
  kbUnits.update();
  while (!kbUnit.empty()) {
    const auto evt = kbUnit.oldest();
    if (evt.type == m5::unit::tab5_keyboard::EventType::Hid) {
      uint8_t kc = evt.hid.keycode;
      if (kc && kc != kbLastKey) kbdKey(kc, evt.modifier);
      kbLastKey = kc;
    }
    kbUnit.discard();
  }
}
#else
#define HAS_KBD 0
static bool kbOk = false;
static void kbdBegin() {}
static void kbdLoop() {}
#endif
