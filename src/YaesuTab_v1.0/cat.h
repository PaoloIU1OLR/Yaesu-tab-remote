// ============================================================================
//  cat.h  -  YaesuTab  -  IU1OLR   (stessa base di YaesuAdv v1.0)
//  USB host (porta USB-A del Tab5) verso il chip CAT (Silicon Labs CP210x)
//  delle radio Yaesu + CAT.
//  Tab5 / ESP32-P4: la USB-A e' il controller High-Speed. Limite noto di
//  ESP-IDF 5.5: un dispositivo Full-Speed (il CP210x) dietro un hub
//  High-Speed non viene gestito (manca il Transaction Translator). FT-891
//  (nessun hub) e' a posto; per le radio con hub interno serve una prova:
//  la scheda INFO del Tab5 mostra i dispositivi USB visti e la loro velocita'.
//  - Hub USB interno (FT-991/A, FTDX10, FTDX101, FT-710): tra i dispositivi
//    collegati si apre solo il chip Silicon Labs, gli altri (scheda audio,
//    FT4222...) si ignorano.
//  - Velocita' CAT automatica: prova 4800 / 9600 / 19200 / 38400 / 115200
//    finche' la radio risponde a "ID;".
//  - Modello riconosciuto dalla risposta a "ID;".
//  I callback USB riempiono solo rxStream; tutto il resto gira nel loop().
//
//  Coda comandi: ogni voce e' un comando CAT; se "expect" non e' vuoto si
//  aspetta la risposta che inizia con quel prefisso (max CAT_WAIT_MS).
//  Due code: "utente" (pagina web, priorita') e "polling".
// ============================================================================
#pragma once
#include "usb/usb_host.h"
#include "usb/usb_helpers.h"
#include "freertos/semphr.h"
#include "freertos/stream_buffer.h"

// lingua: false = italiano, true = inglese (impostazioni del Tab5 / pagina web)
static bool langEn = false;
#define TR(it, en) (langEn ? (en) : (it))

static const uint32_t CAT_BAUDS[] = {4800, 9600, 19200, 38400, 115200};
#define CAT_NBAUD 5
static int catBaudSel = 0;          // 0 = automatica, 1..5 = CAT_BAUDS[sel-1]
static int catBaudIdx = 0;          // velocita' in uso (indice in CAT_BAUDS)
static int catIntf    = 0;          // CP2105: 0 = Enhanced (CAT), 1 = Standard

#define CAT_WAIT_MS 300
#define SILABS_VID  0x10C4

// richieste vendor CP210x
#define CP_IFC_ENABLE    0x00
#define CP_SET_LINE_CTL  0x03
#define CP_SET_MHS       0x07
#define CP_SET_BAUDRATE  0x1E
#define CP_REQTYPE_OUT   0x41

// ---------------- modelli ----------------
struct ModelInfo {
  const char *id;        // risposta a ID;
  const char *key;       // chiave per la pagina web / tabella menu
  const char *name;
  uint8_t exLen;         // cifre del codice menu nel comando EX
  const char *rateItem;  // voce CAT RATE (non modificabile dalla pagina)
  const char *blockPfx;  // voci EX vietate (reset / manutenzione), "" = nessuna
};
static const ModelInfo MODELS[] = {
  {"0650", "891",   "FT-891",    4, "0506",   "1701"},
  {"0670", "991",   "FT-991A",   3, "031",    ""},
  {"0570", "991",   "FT-991",    3, "031",    ""},
  {"0761", "dx10",  "FTDX10",    6, "030108", "05"},
  {"0681", "dx101", "FTDX101D",  6, "030111", "05"},
  {"0682", "dx101", "FTDX101MP", 6, "030111", "05"},
  {"0800", "710",   "FT-710",    6, "030105", "05"},
};
#define N_MODELS (sizeof(MODELS) / sizeof(MODELS[0]))
static const ModelInfo *model = nullptr;      // nullptr = non ancora riconosciuto

// ---------------- stato USB ----------------
static volatile bool uHostReady = false, uClientReady = false;
static usb_host_client_handle_t uClient = nullptr;
static volatile uint8_t uNewQ[8];             // indirizzi dei nuovi dispositivi (anche dietro hub)
static volatile uint8_t uNewH = 0, uNewT = 0;
static volatile bool uGone = false;
static usb_device_handle_t volatile uGoneHdl = nullptr;
static usb_device_handle_t uDev = nullptr;
static bool uClaimed = false;
static int uCurIntf = -1;
static uint8_t uEpIn = 0, uEpOut = 0;
static uint16_t uMpsIn = 64;
static uint16_t uVid = 0, uPid = 0;
static usb_transfer_t *uCtrl = nullptr, *uIn = nullptr, *uOut = nullptr;
static SemaphoreHandle_t uCtrlSem, uOutSem, uInStopSem;
static volatile usb_transfer_status_t uCtrlSt, uOutSt;
static volatile bool uInRun = false;
static StreamBufferHandle_t rxStream;
static String usbMsg = "";

// dispositivi USB visti (diagnostica per i tester, scheda INFO)
struct USeen { uint16_t vid, pid; uint8_t speed, cls; };
static USeen uSeen[8];
static int nSeen = 0;
static void uSeenAdd(uint16_t v, uint16_t p, uint8_t sp, uint8_t cls) {
  for (int i = 0; i < nSeen; i++) if (uSeen[i].vid == v && uSeen[i].pid == p) { uSeen[i].speed = sp; return; }
  if (nSeen < 8) uSeen[nSeen++] = {v, p, sp, cls};
}
static const char *speedName(uint8_t sp) { return sp == USB_SPEED_HIGH ? "HS 480M" : sp == USB_SPEED_FULL ? "FS 12M" : "LS 1.5M"; }

// ---------------- stato radio ----------------
struct RadioState {
  uint32_t fa = 0, fb = 0;
  char     mode = '0';
  int pc = -1, ag = -1, rg = -1, sq = -1;
  int nb = -1, nl = -1, nr = -1, rl = -1, bc = -1;
  int bpOn = -1, bpF = -1, coOn = -1, coF = -1, apfOn = -1, apfF = -1;
  int gt = -1, sh = -1, na = -1, is = 0, isOk = 0;
  int ks = -1, kp = -1, vx = -1, mg = -1, ra = -1, pa = -1, lk = -1, ac = -1;
  int sm = 0, po = 0, swr = 0, alc = 0, comp = 0, tx = 0;
  String id;
};
static RadioState rs;
static bool aiOn = false;                 // Auto Information attivo sulla radio
static uint32_t catLastRx = 0;            // ultima risposta valida
static bool catOk() { return uClaimed && catLastRx && millis() - catLastRx < 3000; }

// valori del menu (EX): codice (3/4/6 cifre) -> valore
#define EX_MAX 260
struct ExVal { char code[7]; char val[9]; };
static ExVal exVals[EX_MAX];
static int exCount = 0;
static uint32_t exGen = 0;                // aumenta a ogni valore ricevuto

static void exClear() { exCount = 0; exGen++; }
static void exStore(const String &code, const String &val) {
  for (int i = 0; i < exCount; i++)
    if (code == exVals[i].code) { strlcpy(exVals[i].val, val.c_str(), sizeof(exVals[i].val)); exGen++; return; }
  if (exCount >= EX_MAX) return;
  strlcpy(exVals[exCount].code, code.c_str(), sizeof(exVals[exCount].code));
  strlcpy(exVals[exCount].val, val.c_str(), sizeof(exVals[exCount].val));
  exCount++; exGen++;
}

// ---------------- console ----------------
static String   conBuf;
static uint32_t conBase = 0;
static void conAdd(const String &s) {
  conBuf += s; conBuf += '\n';
  if (conBuf.length() > 6000) { int cut = conBuf.length() - 4500; conBuf.remove(0, cut); conBase += cut; }
}

// ================= task e callback USB =================
static void uLibTask(void *) {
  usb_host_config_t cfg = {};
  cfg.skip_phy_setup = false;
  cfg.intr_flags = ESP_INTR_FLAG_LEVEL1;
  if (usb_host_install(&cfg) != ESP_OK) { usbMsg = TR("Errore avvio USB host", "USB host start error"); vTaskDelete(nullptr); }
  uHostReady = true;
  while (true) {
    uint32_t f = 0;
    usb_host_lib_handle_events(portMAX_DELAY, &f);
    if (f & USB_HOST_LIB_EVENT_FLAGS_NO_CLIENTS) usb_host_device_free_all();
  }
}

static void uClientCb(const usb_host_client_event_msg_t *m, void *) {
  if (m->event == USB_HOST_CLIENT_EVENT_NEW_DEV) {
    uint8_t nx = (uNewT + 1) % 8;
    if (nx != uNewH) { uNewQ[uNewT] = m->new_dev.address; uNewT = nx; }
  } else if (m->event == USB_HOST_CLIENT_EVENT_DEV_GONE) {
    uGoneHdl = m->dev_gone.dev_hdl;
    uGone = true;
  }
}

static void uClientTask(void *) {
  while (!uHostReady) vTaskDelay(pdMS_TO_TICKS(10));
  usb_host_client_config_t c = {};
  c.is_synchronous = false;
  c.max_num_event_msg = 8;
  c.async.client_event_callback = uClientCb;
  c.async.callback_arg = nullptr;
  if (usb_host_client_register(&c, &uClient) != ESP_OK) { usbMsg = TR("Errore client USB", "USB client error"); vTaskDelete(nullptr); }
  uClientReady = true;
  while (true) usb_host_client_handle_events(uClient, portMAX_DELAY);
}

static void uCtrlCb(usb_transfer_t *t) { uCtrlSt = t->status; xSemaphoreGive(uCtrlSem); }
static void uOutCb(usb_transfer_t *t)  { uOutSt = t->status;  xSemaphoreGive(uOutSem); }
static void uInCb(usb_transfer_t *t) {
  if (t->status == USB_TRANSFER_STATUS_COMPLETED && t->actual_num_bytes > 0)
    xStreamBufferSend(rxStream, t->data_buffer, t->actual_num_bytes, 0);
  if (uInRun && t->status == USB_TRANSFER_STATUS_COMPLETED) {
    if (usb_host_transfer_submit(t) == ESP_OK) return;
  }
  uInRun = false;
  xSemaphoreGive(uInStopSem);
}

// ================= CP210x =================
static bool cpCtrl(uint8_t req, uint16_t value, const uint8_t *data, uint16_t len) {
  usb_setup_packet_t *s = (usb_setup_packet_t *)uCtrl->data_buffer;
  s->bmRequestType = CP_REQTYPE_OUT;
  s->bRequest = req;
  s->wValue = value;
  s->wIndex = (uint16_t)uCurIntf;
  s->wLength = len;
  if (len) memcpy(uCtrl->data_buffer + sizeof(usb_setup_packet_t), data, len);
  uCtrl->num_bytes = sizeof(usb_setup_packet_t) + len;
  uCtrl->device_handle = uDev;
  uCtrl->bEndpointAddress = 0;
  uCtrl->callback = uCtrlCb;
  uCtrl->context = nullptr;
  uCtrl->timeout_ms = 1000;
  if (usb_host_transfer_submit_control(uClient, uCtrl) != ESP_OK) return false;
  if (xSemaphoreTake(uCtrlSem, pdMS_TO_TICKS(1500)) != pdTRUE) return false;
  return uCtrlSt == USB_TRANSFER_STATUS_COMPLETED;
}

static bool cpConfigure() {
  bool ok = cpCtrl(CP_IFC_ENABLE, 0x0001, nullptr, 0);
  uint32_t b = CAT_BAUDS[catBaudIdx];
  uint8_t bb[4] = {(uint8_t)b, (uint8_t)(b >> 8), (uint8_t)(b >> 16), (uint8_t)(b >> 24)};
  ok &= cpCtrl(CP_SET_BAUDRATE, 0, bb, 4);
  ok &= cpCtrl(CP_SET_LINE_CTL, 0x0802, nullptr, 0);   // 8 bit, nessuna parita', 2 stop (va bene anche con 1 stop)
  ok &= cpCtrl(CP_SET_MHS, 0x0302, nullptr, 0);        // RTS alto, DTR basso (niente PTT/keying)
  return ok;
}

static void uStopIn() {
  if (!uInRun) return;
  uInRun = false;
  usb_host_endpoint_halt(uDev, uEpIn);
  usb_host_endpoint_flush(uDev, uEpIn);
  xSemaphoreTake(uInStopSem, pdMS_TO_TICKS(500));
  usb_host_endpoint_clear(uDev, uEpIn);
}

static void uCloseIntf() {
  if (!uDev) return;
  uStopIn();
  if (uClaimed) usb_host_interface_release(uClient, uDev, uCurIntf);
  uClaimed = false;
  uCurIntf = -1;
}

static bool uOpenIntf(int n) {
  const usb_config_desc_t *cd;
  if (usb_host_get_active_config_descriptor(uDev, &cd) != ESP_OK) { usbMsg = TR("Descrittore USB non letto", "USB descriptor not read"); return false; }
  int off = 0;
  const usb_intf_desc_t *id = usb_parse_interface_descriptor(cd, n, 0, &off);
  if (!id) { usbMsg = String(TR("Porta USB ", "USB port ")) + n + TR(" assente", " missing"); return false; }
  uEpIn = uEpOut = 0;
  for (int i = 0; i < id->bNumEndpoints; i++) {
    int eoff = off;
    const usb_ep_desc_t *ep = usb_parse_endpoint_descriptor_by_index(id, i, cd->wTotalLength, &eoff);
    if (!ep || (ep->bmAttributes & 0x03) != USB_BM_ATTRIBUTES_XFER_BULK) continue;
    if (ep->bEndpointAddress & 0x80) { uEpIn = ep->bEndpointAddress; uMpsIn = ep->wMaxPacketSize & 0x7FF; }
    else uEpOut = ep->bEndpointAddress;
  }
  if (!uEpIn || !uEpOut) { usbMsg = TR("Endpoint USB non trovati", "USB endpoints not found"); return false; }
  if (usb_host_interface_claim(uClient, uDev, n, 0) != ESP_OK) { usbMsg = TR("Porta USB occupata", "USB port busy"); return false; }
  uClaimed = true;
  uCurIntf = n;
  if (!cpConfigure()) usbMsg = TR("Configurazione seriale KO", "Serial setup failed");
  else usbMsg = TR("Porta aperta", "Port open");
  uIn->device_handle = uDev;
  uIn->bEndpointAddress = uEpIn;
  uIn->callback = uInCb;
  uIn->context = nullptr;
  uIn->num_bytes = uMpsIn;
  uIn->timeout_ms = 0;
  uInRun = true;
  if (usb_host_transfer_submit(uIn) != ESP_OK) { uInRun = false; usbMsg = TR("Ricezione USB KO", "USB receive failed"); return false; }
  return true;
}

// apre un dispositivo appena collegato; tiene solo il chip CAT Silicon Labs
static void uOpenDevice(uint8_t addr) {
  if (uDev) return;                                  // ne abbiamo gia' uno
  usb_device_handle_t h;
  if (usb_host_device_open(uClient, addr, &h) != ESP_OK) return;
  const usb_device_desc_t *dd;
  if (usb_host_get_device_descriptor(h, &dd) == ESP_OK) {
    usb_device_info_t di;
    uint8_t sp = (usb_host_device_info(h, &di) == ESP_OK) ? (uint8_t)di.speed : 0xFF;
    uSeenAdd(dd->idVendor, dd->idProduct, sp, dd->bDeviceClass);
  }
  if (usb_host_get_device_descriptor(h, &dd) != ESP_OK || dd->idVendor != SILABS_VID) {
    usb_host_device_close(uClient, h);               // scheda audio, hub, FT4222...: non ci interessa
    return;
  }
  uDev = h;
  uVid = dd->idVendor; uPid = dd->idProduct;
  uOpenIntf(catIntf);
}

static void uCloseDevice() {
  uCloseIntf();
  if (uDev) usb_host_device_close(uClient, uDev);
  uDev = nullptr;
  uVid = uPid = 0;
}

static bool uWrite(const String &s) {
  if (!uDev || !uClaimed || s.length() == 0 || s.length() > 64) return false;
  memcpy(uOut->data_buffer, s.c_str(), s.length());
  uOut->num_bytes = s.length();
  uOut->device_handle = uDev;
  uOut->bEndpointAddress = uEpOut;
  uOut->callback = uOutCb;
  uOut->context = nullptr;
  uOut->timeout_ms = 1000;
  if (usb_host_transfer_submit(uOut) != ESP_OK) return false;
  if (xSemaphoreTake(uOutSem, pdMS_TO_TICKS(1500)) != pdTRUE) return false;
  return uOutSt == USB_TRANSFER_STATUS_COMPLETED;
}

// ================= velocita' automatica =================
static uint32_t tProbe = 0;
static int probeTries = 0;
static bool baudLocked = false;
static void (*onBaudFound)(int idx) = nullptr;     // per salvarla (nel .ino)

static void catApplyLink() {
  if (!uDev) return;
  if (catBaudSel > 0) catBaudIdx = catBaudSel - 1;
  if (uCurIntf != catIntf) { uCloseIntf(); uOpenIntf(catIntf); }
  else if (uClaimed) { if (!cpConfigure()) usbMsg = TR("Configurazione seriale KO", "Serial setup failed"); }
  catLastRx = 0;
  baudLocked = false; probeTries = 0; tProbe = 0;
}

// ================= coda comandi =================
struct CatItem { String cmd, expect; bool log; };
#define CQ_N 40
static CatItem cqU[CQ_N], cqP[CQ_N];
static int cqUh = 0, cqUt = 0, cqPh = 0, cqPt = 0;
static int cqCount(int h, int t) { return (t - h + CQ_N) % CQ_N; }

static bool cqPush(CatItem *q, int &h, int &t, const String &cmd, const String &expect, bool log) {
  for (int i = h; i != t; i = (i + 1) % CQ_N) if (q[i].cmd == cmd) return true;   // gia' in coda
  int nx = (t + 1) % CQ_N;
  if (nx == h) return false;
  q[t].cmd = cmd; q[t].expect = expect; q[t].log = log;
  t = nx;
  return true;
}
// lettura: "AG0;" -> attende risposta che inizia con "AG0"
static bool catRead(const String &cmd, bool user = false, bool log = false) {
  String e = cmd; e.replace(";", "");
  return user ? cqPush(cqU, cqUh, cqUt, cmd, e, log) : cqPush(cqP, cqPh, cqPt, cmd, e, log);
}
static bool catSet(const String &cmd, bool log = false) { return cqPush(cqU, cqUh, cqUt, cmd, "", log); }

static String catWait;            // prefisso atteso ("" = nessuno)
static bool   catWaitLog = false;
static uint32_t catSentAt = 0, catLastSend = 0;
static String rxLine;

static int toI(const String &s) { return s.toInt(); }
// ultime n cifre di una stringa (per SH: "0xx" oppure "00xx")
static int lastDigits(const String &s, int n) { return s.length() >= (unsigned)n ? s.substring(s.length() - n).toInt() : s.toInt(); }

static void setModel(const String &id) {
  for (size_t i = 0; i < N_MODELS; i++)
    if (id == MODELS[i].id) {
      if (model != &MODELS[i]) { model = &MODELS[i]; exClear(); }
      return;
    }
  model = nullptr;
}

static void catHandle(const String &r) {
  if (r == "?;") { if (catWait.length()) { if (catWaitLog) conAdd(TR("< ?; (comando non accettato)", "< ?; (command rejected)")); catWait = ""; } return; }
  catLastRx = millis();
  if (catWait.length() && r.startsWith(catWait)) {
    if (catWaitLog) conAdd("< " + r);
    catWait = "";
  }
  String b = r.substring(0, r.length() - 1);        // senza ';'
  String c = b.substring(0, 2);
  String p = b.substring(2);
  if      (c == "FA") rs.fa = strtoul(p.c_str(), nullptr, 10);
  else if (c == "FB") rs.fb = strtoul(p.c_str(), nullptr, 10);
  else if (c == "MD" && p.length() >= 2) rs.mode = p[1];
  else if (c == "PC") rs.pc = toI(p);
  else if (c == "AG") rs.ag = toI(p.substring(1));
  else if (c == "RG") rs.rg = toI(p.substring(1));
  else if (c == "SQ") rs.sq = toI(p.substring(1));
  else if (c == "NB") rs.nb = toI(p.substring(1));
  else if (c == "NL") rs.nl = toI(p.substring(1));
  else if (c == "NR") rs.nr = toI(p.substring(1));
  else if (c == "RL") rs.rl = toI(p.substring(1));
  else if (c == "BC") rs.bc = toI(p.substring(1));
  else if (c == "BP" && p.length() >= 5) { int v = toI(p.substring(2)); if (p[1] == '0') rs.bpOn = v; else rs.bpF = v; }
  else if (c == "CO" && p.length() >= 6) {
    int v = toI(p.substring(2));
    switch (p[1]) { case '0': rs.coOn = v; break; case '1': rs.coF = v; break; case '2': rs.apfOn = v; break; case '3': rs.apfF = v; break; }
  }
  else if (c == "GT") rs.gt = toI(p.substring(1));
  else if (c == "SH" && p.length() >= 3) rs.sh = lastDigits(p, 2);
  else if (c == "NA") rs.na = toI(p.substring(1));
  else if (c == "IS") {                               // "0+0100" (891/991) o "00+0100" (FTDX10/101/710)
    int s = p.indexOf('+'); if (s < 0) s = p.indexOf('-');
    if (s >= 0) { rs.is = toI(p.substring(s + 1)); if (p[s] == '-') rs.is = -rs.is; rs.isOk = 1; }
  }
  else if (c == "KS") rs.ks = toI(p);
  else if (c == "KP") rs.kp = toI(p);
  else if (c == "VX") rs.vx = toI(p);
  else if (c == "MG") rs.mg = toI(p);
  else if (c == "RA") rs.ra = toI(p.substring(1));
  else if (c == "PA") rs.pa = toI(p.substring(1));
  else if (c == "LK") rs.lk = toI(p);
  else if (c == "AC" && p.length() >= 3) rs.ac = p[2] - '0';
  else if (c == "SM") rs.sm = toI(p.substring(1, 4));
  else if (c == "RM" && p.length() >= 4) {            // "5xxx" oppure "5xxx000"
    int v = toI(p.substring(1, 4));
    switch (p[0]) { case '3': rs.comp = v; break; case '4': rs.alc = v; break; case '5': rs.po = v; break; case '6': rs.swr = v; break; }
  }
  else if (c == "TX") rs.tx = toI(p);
  else if (c == "AI") aiOn = toI(p) > 0;
  else if (c == "ID") {
    rs.id = p;
    setModel(p);
    if (!baudLocked) {
      baudLocked = true;
      if (onBaudFound) onBaudFound(catBaudIdx);
    }
  }
  else if (c == "EX" && model && (int)p.length() > model->exLen) {
    exStore(p.substring(0, model->exLen), p.substring(model->exLen));
  }
}

static void catPumpRx() {
  uint8_t buf[64];
  size_t n;
  while ((n = xStreamBufferReceive(rxStream, buf, sizeof(buf), 0)) > 0) {
    for (size_t i = 0; i < n; i++) {
      char ch = (char)buf[i];
      if (ch < 32 || ch > 126) continue;
      rxLine += ch;
      if (ch == ';') { catHandle(rxLine); rxLine = ""; }
      else if (rxLine.length() > 48) rxLine = "";
    }
  }
}

// polling periodico della radio
static const char *SLOW_READS[] = {
  "FB;", "PC;", "AG0;", "RG0;", "SQ0;", "NB0;", "NL0;", "NR0;", "RL0;", "BC0;",
  "BP00;", "BP01;", "CO00;", "CO01;", "CO02;", "CO03;", "GT0;", "SH0;", "NA0;",
  "IS0;", "KS;", "KP;", "VX;", "MG;", "RA0;", "PA0;", "LK;", "AC;"
};
static uint32_t tFast = 0, tMid = 0, tSlow = 0;
static uint32_t tAi = 0;   // Auto Information: riattivata ogni 60 s (la radio la azzera allo spegnimento)

static void catPoll() {
  if (!uClaimed) return;
  uint32_t now = millis();

  // ricerca velocita': finche' la radio non risponde a ID; si provano le velocita'
  if (!baudLocked) {
    if (now - tProbe > 700) {
      tProbe = now;
      if (catBaudSel == 0 && probeTries >= 2) {
        probeTries = 0;
        catBaudIdx = (catBaudIdx + 1) % CAT_NBAUD;
        cpConfigure();
        rxLine = "";
      }
      probeTries++;
      usbMsg = String(TR("Ricerca radio a ", "Looking for the radio at ")) + String(CAT_BAUDS[catBaudIdx]) + " baud";
      uWrite("ID;");
    }
    return;
  }

  int pend = cqCount(cqPh, cqPt);
  if (catOk() && (tAi == 0 || now - tAi > 60000)) { tAi = now; catSet("AI1;"); catRead("AI;"); }
  if (now - tFast > 300 && pend < 6) {
    tFast = now;
    if (rs.tx) { catRead("RM5;"); catRead("RM6;"); catRead("RM4;"); }
    else catRead("SM0;");
    catRead("TX;");
  }
  if (now - tMid > (aiOn ? 2000u : 600u) && pend < 6) { tMid = now; catRead("FA;"); catRead("MD0;"); }
  if (now - tSlow > 4000 && pend == 0) {
    tSlow = now;
    catRead("ID;");
    for (auto s : SLOW_READS) catRead(s);
  }
  // radio muta per molto tempo (spenta, velocita' cambiata): si ricomincia la ricerca
  if (catLastRx && now - catLastRx > 8000) { baudLocked = false; probeTries = 0; catLastRx = 0; }
}

static void catTick() {
  // eventi USB: nuovi dispositivi (la radio, o quelli dietro al suo hub interno)
  while (uNewH != uNewT) {
    uint8_t a = uNewQ[uNewH]; uNewH = (uNewH + 1) % 8;
    if (!uDev) {
      uOpenDevice(a);
      if (uDev) {
        rs = RadioState(); model = nullptr; exClear();
        tSlow = 0; tAi = 0; aiOn = false;
        baudLocked = false; probeTries = 0; tProbe = 0;
        if (catBaudSel > 0) { catBaudIdx = catBaudSel - 1; cpConfigure(); }
      }
    }
  }
  if (uGone) {
    uGone = false;
    if (uDev && uGoneHdl == uDev) {
      uCloseDevice();
      usbMsg = TR("Radio scollegata", "Radio disconnected");
      catLastRx = 0; model = nullptr;
      aiOn = false; tAi = 0; baudLocked = false;
      cqUh = cqUt = cqPh = cqPt = 0;
      catWait = "";
    }
  }

  catPumpRx();
  catPoll();

  if (!uClaimed || !baudLocked) return;
  uint32_t now = millis();
  if (catWait.length()) {
    if (now - catSentAt < CAT_WAIT_MS) return;
    if (catWaitLog) conAdd(TR("< (nessuna risposta)", "< (no reply)"));
    catWait = "";
  }
  if (now - catLastSend < 12) return;               // piccola pausa tra i comandi

  CatItem it;
  if (cqUh != cqUt)      { it = cqU[cqUh]; cqUh = (cqUh + 1) % CQ_N; }
  else if (cqPh != cqPt) { it = cqP[cqPh]; cqPh = (cqPh + 1) % CQ_N; }
  else return;

  if (it.log) conAdd("> " + it.cmd);
  if (uWrite(it.cmd)) {
    catLastSend = millis();
    if (it.expect.length()) { catWait = it.expect; catWaitLog = it.log; catSentAt = catLastSend; }
  } else if (it.log) conAdd(TR("! invio USB fallito", "! USB send failed"));
}

static bool catBegin() {
  uCtrlSem = xSemaphoreCreateBinary();
  uOutSem = xSemaphoreCreateBinary();
  uInStopSem = xSemaphoreCreateBinary();
  rxStream = xStreamBufferCreate(2048, 1);
  xTaskCreatePinnedToCore(uLibTask, "usbLib", 4096, nullptr, 5, nullptr, 0);
  xTaskCreatePinnedToCore(uClientTask, "usbCli", 4096, nullptr, 5, nullptr, 0);
  uint32_t t0 = millis();
  while (!uClientReady && millis() - t0 < 3000) delay(10);
  if (!uClientReady) return false;
  usb_host_transfer_alloc(64 + sizeof(usb_setup_packet_t), 0, &uCtrl);
  usb_host_transfer_alloc(64, 0, &uIn);
  usb_host_transfer_alloc(64, 0, &uOut);
  return true;
}

// nomi dei modi (codici MD)
static const char *modeName(char m) {
  switch (m) {
    case '1': return "LSB";   case '2': return "USB";    case '3': return "CW-U";  case '4': return "FM";
    case '5': return "AM";    case '6': return "RTTY-L"; case '7': return "CW-L";  case '8': return "DATA-L";
    case '9': return "RTTY-U";case 'A': return "DATA-FM";case 'B': return "FM-N";  case 'C': return "DATA-U";
    case 'D': return "AM-N";
    case 'E': return (model && !strcmp(model->key, "991")) ? "C4FM" : "PSK";
    case 'F': return "DATA-FM-N";
    default:  return "";
  }
}

static String fmtFreq(uint32_t hz) {
  char b[20];
  snprintf(b, sizeof(b), "%lu.%03lu.%03lu", (unsigned long)(hz / 1000000), (unsigned long)((hz / 1000) % 1000), (unsigned long)(hz % 1000));
  return String(b);
}
