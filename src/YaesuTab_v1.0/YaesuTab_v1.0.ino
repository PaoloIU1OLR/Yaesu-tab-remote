/*
  YaesuTab v1.0  -  IU1OLR
  Radio Yaesu comandate dal M5Stack Tab5 via USB-A (host), gestite dallo
  schermo touch del Tab5 e dalla pagina web (smartphone / tablet / PC):
  frequenza, modi, bande, livelli, filtri, DSP, misure, memorie rapide e
  tutto il menu della radio (EX). Versione per Tab5 di YaesuAdv v1.0.

  Radio: FT-891, FT-991 / FT-991A, FTDX10, FTDX101D / FTDX101MP, FT-710.
  Il modello si riconosce da solo (risposta a "ID;"), la velocita' CAT anche:
  sulla radio non va impostato nulla. BETA: da provare su ogni modello.
  Le radio con scheda audio USB hanno un hub interno: il firmware apre solo
  il chip CAT Silicon Labs e ignora gli altri dispositivi. Limite dell'ESP32-P4
  (ESP-IDF 5.5): un dispositivo Full-Speed dietro un hub High-Speed non e'
  gestito, quindi per queste radio serve una prova (scheda INFO del Tab5).

  Dal Tab5 si gestisce tutto, anche senza telefono. Tre pagine:
   RADIO       frequenza grande (tocca = tastierino, trascina = sintonia),
               S-meter / PO-SWR-ALC, passo, bande, modi, potenza, ATT, IPO/AMP,
               AGC, NB, DNR, Narrow, A/B, Lock, 6 memorie rapide (le stesse
               della pagina web)
   LIVELLI     potenza, AF, RF, squelch, mic, larghezza, IF shift, livelli
               NB/DNR, notch, contour, CW velocita'/pitch, NB, DNR, DNF, notch,
               contour, APF, Narrow, VOX, tuner, AGC
   MENU RADIO  tutto il menu EX del modello, per gruppi, modificabile a tocco
  IMPOST.: WIFI (codici QR), IMPOSTAZIONI (nome e password della rete, velocita'
  CAT, porta USB, lingua, rotazione), INFO (radio, dispositivi USB, contatti).
  Rotazione automatica col sensore (giroscopio) oppure fissa.
  Italiano / English: impostazioni del Tab5 o pulsante IT/EN nella pagina.
  Tastiera "Tab5 Keyboard" facoltativa (libreria M5Unit-KEYBOARD): frecce,
  INVIO, ESC, TAB, F1-F3; elenco dei tasti in kbd.h.

  File del progetto:
    YaesuTab_v1.0.ino  avvio, WiFi, server web
    cat.h              USB host (con hub) + CAT Yaesu, modelli, velocita' automatica
    ui.h               schermata di avvio, barra alta, pagina RADIO, impostazioni
    pages.h            pagine LIVELLI e MENU RADIO
    kbd.h              tastiera Tab5 Keyboard (facoltativa)
    splash_image.h     immagine d'avvio (GENERATA da tools/make_splash.py)
    menus_c.h          menu per modello per lo schermo (GENERATO da tools/gen_menus.py --c)
    web.h              pagina web (uguale a YaesuAdv)
    menus.h            tabelle del menu per modello (GENERATO da tools/gen_menus.py)

  Arduino IDE: scheda "M5Tab5" (core M5Stack 3.3.x), Flash 16 MB, PSRAM enabled,
  partizione predefinita, USB Mode "Hardware CDC".
  Librerie: M5Unified, M5GFX (facoltativa M5Unit-KEYBOARD).

  WiFi: al primo avvio crea la rete "YaesuTab" (password yaesutab73), modificabili
  dalle impostazioni; inquadra il QR in IMPOST. > WIFI oppure apri http://192.168.4.1.
  Dalla pagina web ("WiFi") puoi inserire la rete di casa: se non risponde
  entro 15 s torna da solo alla rete del Tab5.

  Sicurezza: il firmware non manda mai la radio in trasmissione (TX1/TX2
  bloccati), tiene DTR basso, rifiuta la modifica della voce CAT RATE e le
  voci di reset / manutenzione.

  Licenza PolyForm Noncommercial 1.0.0 (vedi LICENSE).
  Non affiliato a Yaesu Musen Co., Ltd.
*/

#define FW_VERSION "v1.0"

#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>

#define MDNS_NAME "yaesutab"

#include "cat.h"
#include "web.h"
#include "menus.h"

static WebServer   server(80);
static Preferences prefs;
static bool apMode = false;

#include "ui.h"
#include "kbd.h"

// pin SDIO del modulo WiFi ESP32-C6 del Tab5
#define SDIO2_CLK GPIO_NUM_12
#define SDIO2_CMD GPIO_NUM_13
#define SDIO2_D0  GPIO_NUM_11
#define SDIO2_D1  GPIO_NUM_10
#define SDIO2_D2  GPIO_NUM_9
#define SDIO2_D3  GPIO_NUM_8
#define SDIO2_RST GPIO_NUM_15

// ============================================================================
//  impostazioni
// ============================================================================
static void saveBaud(int idx) {         // velocita' CAT trovata: si riparte subito giusti
  prefs.begin("yaesutab", false);
  if (prefs.getUChar("lastbaud", 255) != idx) prefs.putUChar("lastbaud", idx);
  prefs.end();
}
static void loadCfg() {
  prefs.begin("yaesutab", true);
  loadUiPrefs(prefs);
  prefs.end();
}
static void onCfgSave() {               // lingua, CAT, rotazione, passo
  prefs.begin("yaesutab", false);
  prefs.putUChar("lang", langEn ? 1 : 0);
  prefs.putUChar("baudsel", catBaudSel);
  prefs.putUChar("intf", catIntf);
  prefs.putBool("autorot", uiAutoRot);
  prefs.putUChar("rot", uiRot);
  prefs.putUChar("step", stepIdx);
  prefs.end();
}
static void onNetSave() {               // nome e password della rete del Tab5
  prefs.begin("yaesutab", false);
  prefs.putString("apssid", setSsid); prefs.putString("appass", setPass);
  prefs.end();
  msgScreen(TR("Salvato - riavvio...", "Saved - restarting..."));
  delay(800);
  ESP.restart();
}

// ============================================================================
//  WiFi
// ============================================================================
static String qrEsc(const String &s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) { char c = s[i]; if (c == '\\' || c == ';' || c == ',' || c == ':' || c == '"') o += '\\'; o += c; }
  return o;
}
static void wifiStart() {
  WiFi.setPins(SDIO2_CLK, SDIO2_CMD, SDIO2_D0, SDIO2_D1, SDIO2_D2, SDIO2_D3, SDIO2_RST);
  prefs.begin("yaesutab", true);
  String ssid = prefs.getString("ssid", ""), pass = prefs.getString("pass", "");
  prefs.end();
  if (ssid.length()) {
    splashStatus(String(TR("Collegamento a ", "Connecting to ")) + ssid + " ...", 60);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(ssid.c_str(), pass.c_str());
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(200);
    if (WiFi.status() == WL_CONNECTED) {
      apMode = false;
      uiNet = WiFi.localIP().toString() + "  (" MDNS_NAME ".local)";
      uiUrl = "http://" + WiFi.localIP().toString();
      uiWifiQR = "";
      return;
    }
    WiFi.disconnect(true);
    splashStatus(TR("Rete di casa non trovata", "Home network not found"), 70);
    delay(600);
  }
  apMode = true;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(apSsid.c_str(), apPass.length() ? apPass.c_str() : nullptr);
  uiNet = "WiFi " + apSsid + "  " + WiFi.softAPIP().toString();
  uiUrl = "http://" + WiFi.softAPIP().toString();
  uiWifiQR = apPass.length() ? "WIFI:T:WPA;S:" + qrEsc(apSsid) + ";P:" + qrEsc(apPass) + ";;"
                             : "WIFI:T:nopass;S:" + qrEsc(apSsid) + ";;";
}

// ============================================================================
//  server web (uguale a YaesuAdv)
// ============================================================================
static String jsEsc(const String &s) {
  String o; o.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if (c == '\n') o += "\\n";
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}

// comando CAT valido e "sicuro" da pagina web
static bool cmdAllowed(String &c, String &why) {
  c.trim(); c.toUpperCase();
  if (!c.length()) { why = TR("vuoto", "empty"); return false; }
  if (!c.endsWith(";")) c += ";";
  if (c.length() < 3 || c.length() > 40) { why = TR("lunghezza", "length"); return false; }
  for (size_t i = 0; i < c.length(); i++) {
    char ch = c[i];
    if (!(isalnum((unsigned char)ch) || ch == '+' || ch == '-' || ch == ';' || ch == ' ')) { why = TR("carattere non valido", "invalid character"); return false; }
  }
  if (c.indexOf(';') != (int)c.length() - 1) { why = TR("un comando alla volta", "one command at a time"); return false; }
  if (c.startsWith("TX") && c != "TX;" && c != "TX0;") { why = TR("trasmissione bloccata", "transmit blocked"); return false; }
  if (c.startsWith("EX")) {
    if (!model) { why = TR("modello non riconosciuto", "model not recognized"); return false; }
    String code = c.substring(2, 2 + model->exLen);
    bool isSet = (int)c.length() > 2 + model->exLen + 1;
    if (isSet && code == model->rateItem) { why = TR("la velocita' CAT si cambia dalla radio", "change the CAT rate on the radio"); return false; }
    if (model->blockPfx[0] && code.startsWith(model->blockPfx)) { why = TR("voce di reset / manutenzione bloccata", "reset / maintenance item blocked"); return false; }
  }
  return true;
}

static void hState() {
  String j; j.reserve(700);
  j = "{";
  j += "\"usb\":" + String(uDev ? "true" : "false");
  j += ",\"ok\":" + String(catOk() ? "true" : "false");
  j += ",\"msg\":\"" + jsEsc(usbMsg) + "\"";
  j += ",\"baud\":" + String(CAT_BAUDS[catBaudIdx]);
  j += ",\"id\":\"" + jsEsc(rs.id) + "\"";
  j += ",\"model\":\"" + String(model ? model->key : "") + "\"";
  j += ",\"mname\":\"" + String(model ? model->name : "") + "\"";
  j += ",\"autob\":" + String(catBaudSel == 0 ? "true" : "false");
  j += ",\"fa\":" + String(rs.fa) + ",\"fb\":" + String(rs.fb);
  j += ",\"md\":\"" + String(rs.mode) + "\"";
  j += ",\"pc\":" + String(rs.pc) + ",\"ag\":" + String(rs.ag) + ",\"rg\":" + String(rs.rg) + ",\"sq\":" + String(rs.sq);
  j += ",\"nb\":" + String(rs.nb) + ",\"nl\":" + String(rs.nl) + ",\"nr\":" + String(rs.nr) + ",\"rl\":" + String(rs.rl);
  j += ",\"bc\":" + String(rs.bc) + ",\"bpOn\":" + String(rs.bpOn) + ",\"bpF\":" + String(rs.bpF);
  j += ",\"coOn\":" + String(rs.coOn) + ",\"coF\":" + String(rs.coF) + ",\"apfOn\":" + String(rs.apfOn) + ",\"apfF\":" + String(rs.apfF);
  j += ",\"gt\":" + String(rs.gt) + ",\"sh\":" + String(rs.sh) + ",\"na\":" + String(rs.na);
  j += ",\"is\":" + String(rs.isOk ? rs.is : -9999);
  j += ",\"ks\":" + String(rs.ks) + ",\"kp\":" + String(rs.kp) + ",\"vx\":" + String(rs.vx) + ",\"mg\":" + String(rs.mg);
  j += ",\"ra\":" + String(rs.ra) + ",\"pa\":" + String(rs.pa) + ",\"lk\":" + String(rs.lk) + ",\"ac\":" + String(rs.ac);
  j += ",\"sm\":" + String(rs.sm) + ",\"po\":" + String(rs.po) + ",\"swr\":" + String(rs.swr) + ",\"alc\":" + String(rs.alc);
  j += ",\"tx\":" + String(rs.tx);
  j += ",\"exg\":" + String(exGen);
  j += ",\"ai\":" + String(aiOn ? 1 : 0);
  j += ",\"net\":\"" + jsEsc(uiNet) + "\"";
  j += ",\"lang\":\"" + String(langEn ? "en" : "it") + "\"";
  j += ",\"fw\":\"" FW_VERSION "\"}";
  server.send(200, "application/json", j);
}

// /api/cmd?s=<set>&r=<read>   oppure  ?q=<comando console>
static void hCmd() {
  String why;
  if (server.hasArg("q")) {                        // console: invia e registra la risposta
    String c = server.arg("q");
    if (!cmdAllowed(c, why)) { conAdd("! " + c + TR(" rifiutato: ", " rejected: ") + why); server.send(200, "application/json", "{\"ok\":false}"); return; }
    // lettura (es. "FA;", "AG0;", "EX0101;"): si attende la risposta; impostazione: no
    String body = c.substring(0, c.length() - 1);
    bool isRead = body.length() <= 4 || (body.startsWith("EX") && body.length() == 6);
    String e = isRead ? body : String("");
    bool ok = cqPush(cqU, cqUh, cqUt, c, e, true);
    server.send(200, "application/json", ok ? "{\"ok\":true}" : "{\"ok\":false}");
    return;
  }
  bool ok = true;
  if (server.hasArg("s")) {
    String c = server.arg("s");
    if (!cmdAllowed(c, why)) { server.send(200, "application/json", "{\"ok\":false,\"why\":\"" + jsEsc(why) + "\"}"); return; }
    ok &= catSet(c);
  }
  if (server.hasArg("r")) {
    String rlist = server.arg("r");                // piu' letture separate da virgola
    int from = 0;
    while (from < (int)rlist.length()) {
      int comma = rlist.indexOf(',', from);
      if (comma < 0) comma = rlist.length();
      String c = rlist.substring(from, comma);
      from = comma + 1;
      if (cmdAllowed(c, why)) ok &= catRead(c, true);
    }
  }
  server.send(200, "application/json", ok ? "{\"ok\":true}" : String("{\"ok\":false,\"why\":\"") + TR("coda piena", "queue full") + "\"}");
}

// /api/ex?r=0101,0102   lettura voci di menu
static void hEx() {
  String l = server.arg("r");
  int from = 0, n = 0;
  while (from < (int)l.length()) {
    int comma = l.indexOf(',', from);
    if (comma < 0) comma = l.length();
    String c = l.substring(from, comma);
    from = comma + 1;
    bool ok = model && (int)c.length() == model->exLen;
    for (size_t i = 0; ok && i < c.length(); i++) ok = isdigit((unsigned char)c[i]);
    if (ok) {
      if (catRead("EX" + c + ";", true)) n++;
    }
  }
  server.send(200, "application/json", "{\"queued\":" + String(n) + "}");
}

// /api/exv  valori del menu letti finora
static void hExv() {
  String j; j.reserve(exCount * 20 + 40);
  j = "{\"g\":" + String(exGen) + ",\"m\":\"" + String(model ? model->key : "") + "\",\"v\":{";
  for (int i = 0; i < exCount; i++) {
    if (i) j += ",";
    j += "\""; j += exVals[i].code; j += "\":\""; j += exVals[i].val; j += "\"";
  }
  j += "}}";
  server.send(200, "application/json", j);
}

static void hConsole() {
  uint32_t from = strtoul(server.arg("from").c_str(), nullptr, 10);
  uint32_t end = conBase + conBuf.length();
  if (from < conBase || from > end) from = conBase;
  String t = conBuf.substring(from - conBase);
  server.send(200, "application/json", "{\"t\":\"" + jsEsc(t) + "\",\"next\":" + String(end) + "}");
}

static void hWifiScan() {
  int n = WiFi.scanNetworks();
  String j = "[";
  for (int i = 0; i < n && i < 25; i++) {
    if (i) j += ",";
    j += "{\"ssid\":\"" + jsEsc(WiFi.SSID(i)) + "\",\"rssi\":" + String(WiFi.RSSI(i)) + "}";
  }
  j += "]";
  WiFi.scanDelete();
  server.send(200, "application/json", j);
}

static void hWifi() {
  prefs.begin("yaesutab", false);
  if (server.hasArg("forget")) { prefs.remove("ssid"); prefs.remove("pass"); }
  else { prefs.putString("ssid", server.arg("ssid")); prefs.putString("pass", server.arg("pass")); }
  prefs.end();
  server.send(200, "application/json", "{\"ok\":true}");
  msgScreen(TR("Riavvio...", "Restarting..."));
  delay(500);
  ESP.restart();
}

// /api/lang?l=it|en  lingua scelta dalla pagina web (salvata anche per il Tab5)
static void hLang() {
  langEn = server.arg("l") == "en";
  prefs.begin("yaesutab", false);
  prefs.putUChar("lang", langEn ? 1 : 0);
  prefs.end();
  uiDirty = true;
  server.send(200, "application/json", "{\"ok\":true}");
}

// /api/presets  GET: le 6 memorie rapide (JSON salvato com'e')   POST: le salva
static void hPresets() {
  if (server.method() == HTTP_POST) {
    String d = server.arg("plain");
    d.trim();
    if (!d.startsWith("[") || !d.endsWith("]") || d.length() > 1500) {
      server.send(400, "application/json", "{\"ok\":false}");
      return;
    }
    prefs.begin("yaesutab", false);
    prefs.putString("presets", d);
    prefs.end();
    presetsParse(d);                               // i pulsanti sul Tab5 si aggiornano subito
    uiDirty = true;
    server.send(200, "application/json", "{\"ok\":true}");
    return;
  }
  prefs.begin("yaesutab", true);
  String d = prefs.getString("presets", "[]");
  prefs.end();
  server.send(200, "application/json", d.length() ? d : String("[]"));
}

static void webBegin() {
  server.on("/", []() { server.send_P(200, "text/html", WEB_PAGE); });
  server.on("/menu.js", []() {
    String m = server.arg("m");
    PGM_P t = nullptr;
    if (m == "891") t = MENU_891; else if (m == "991") t = MENU_991; else if (m == "dx10") t = MENU_DX10;
    else if (m == "dx101") t = MENU_DX101; else if (m == "710") t = MENU_710;
    if (t) { server.sendHeader("Cache-Control", "max-age=86400"); server.send_P(200, "application/javascript", t); }
    else server.send(404, "text/plain", "");
  });
  server.on("/api/state",    hState);
  server.on("/api/cmd",      hCmd);
  server.on("/api/ex",       hEx);
  server.on("/api/exv",      hExv);
  server.on("/api/console",  hConsole);
  server.on("/api/wifiscan", hWifiScan);
  server.on("/api/wifi",     hWifi);
  server.on("/api/lang",     hLang);
  server.on("/api/presets",  hPresets);
  server.onNotFound([]() { server.sendHeader("Location", "/"); server.send(302, "text/plain", ""); });
  server.begin();
  MDNS.begin(MDNS_NAME);
  MDNS.addService("http", "tcp", 80);
}

// ============================================================================
void setup() {
  auto mc = M5.config();
  M5.begin(mc);
  Serial.begin(115200);
  M5.Display.setBrightness(200);
  loadCfg();
  onBaudFound = saveBaud;
  uiBegin();
  splashShow();

  M5.Power.setExtOutput(true);             // 5 V sulla porta USB-A
  splashStatus(TR("Avvio USB host...", "Starting USB host..."), 25);
  if (!catBegin()) usbMsg = TR("Errore avvio USB host", "USB host start error");
  splashStatus(TR("Tastiera...", "Keyboard..."), 40);
  kbdBegin();
  splashStatus(TR("Avvio WiFi...", "Starting WiFi..."), 55);
  wifiStart();
  splashStatus(TR("Server web...", "Web server..."), 90);
  webBegin();

  uiOnNetSave = onNetSave;
  uiOnCfgSave = onCfgSave;
  splashStatus(String(TR("Pronto  -  ", "Ready  -  ")) + uiUrl, 100);
  delay(1500);
  uiStartInput();                          // da qui il touch e' letto dal task dedicato
  uiDirty = true;
}

void loop() {
  catTick();
  server.handleClient();
  kbdLoop();
  uiLoop();
  delay(2);
}
