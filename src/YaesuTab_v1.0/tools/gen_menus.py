#!/usr/bin/env python3
"""
gen_menus.py - YaesuAdv - IU1OLR
Genera menus.h: le tabelle del menu (comando EX) di ogni modello, come JSON
in flash (PROGMEM). Il Cardputer invia alla pagina solo quella del modello
collegato (/menu.js?m=...).

Fonte dei dati: i "CAT Operation Reference Manual" Yaesu di ciascun modello.
Voce: [codice, NOME come sulla radio, cifre del valore, tipo, descrIT?, descrEN?]
Tipi:
  ['L', [opzioni], base]          lista, codici base..base+n-1
  ['N', min, max, passo, unita', divisore]
  ['S', min, max, unita', passo]  con segno (+/-) nella prima cifra
  ['F', codMax, base, passo, unita']   00=OFF poi base+(n-1)*passo
Gruppi: [da, a, nomeIT, nomeEN] (confronto tra stringhe del codice)

Uso:  python3 tools/gen_menus.py  (dalla cartella del progetto; legge tools/m891.json)
"""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))

# ---------------------------------------------------------------- tipi comuni
LC   = ['F', 19, 100, 50, 'Hz']
HC   = ['F', 67, 700, 50, 'Hz']
SLP  = ['L', ['6 dB/oct', '18 dB/oct']]
ONF  = ['L', ['DISABLE', 'ENABLE']]
OF   = ['L', ['OFF', 'ON']]
L100 = ['N', 0, 100, 1, '']
AGCD = ['N', 20, 4000, 20, 'ms']
PTT3 = ['L', ['DAKY', 'RTS', 'DTR']]
MICR = ['L', ['MIC', 'REAR']]
DUSB = ['L', ['DATA', 'USB']]
BPF  = ['L', ['50-3050 Hz', '100-2900 Hz', '200-2800 Hz', '300-2700 Hz', '400-2600 Hz']]
EQ1  = ['L', ['OFF', '100 Hz', '200 Hz', '300 Hz', '400 Hz', '500 Hz', '600 Hz', '700 Hz']]
EQ2  = ['L', ['OFF', '700 Hz', '800 Hz', '900 Hz', '1000 Hz', '1100 Hz', '1200 Hz', '1300 Hz', '1400 Hz', '1500 Hz']]
EQ3  = ['F', 18, 1500, 100, 'Hz']
EQL20 = ['S', -20, 10, 'dB']
EQL10 = ['S', -10, 10, 'dB']
EQW  = ['N', 1, 10, 1, '']
EQW0 = ['N', 0, 10, 1, '']
RATE4 = ['L', ['4800', '9600', '19200', '38400']]
RATE5 = ['L', ['4800', '9600', '19200', '38400', '115200']]
TOT  = ['L', ['10 ms', '100 ms', '1000 ms', '3000 ms']]
KEYER = ['L', ['OFF', 'BUG', 'ELEKEY-A', 'ELEKEY-B', 'ELEKEY-Y', 'ACS']]
NUMST = ['L', ['1290', 'AUNO', 'AUNT', 'A2NO', 'A2NT', '12NO', '12NT']]
TXTMSG = ['L', ['TEXT', 'MESSAGE']]
NORREV = ['L', ['NOR', 'REV']]
QSK  = ['L', ['15 ms', '20 ms', '25 ms', '30 ms']]
APFW = ['L', ['NARROW', 'MEDIUM', 'WIDE']]
NW   = ['L', ['NARROW', 'WIDE']]
CONTL = ['S', -40, 20, 'dB']
CTCSS = ['L', ['67.0', '69.3', '71.9', '74.4', '77.0', '79.7', '82.5', '85.4', '88.5', '91.5', '94.8', '97.4',
               '100.0', '103.5', '107.2', '110.9', '114.8', '118.8', '123.0', '127.3', '131.8', '136.5', '141.3',
               '146.2', '151.4', '156.7', '159.8', '162.2', '165.5', '167.9', '171.3', '173.8', '177.3', '179.9',
               '183.5', '186.2', '189.9', '192.8', '196.6', '199.5', '203.5', '206.5', '210.7', '218.1', '225.7',
               '229.1', '233.6', '241.8', '250.3', '254.1']]
SHIFTF = ['L', ['170 Hz', '200 Hz', '425 Hz', '850 Hz']]
MARK12 = ['L', ['1275 Hz', '2125 Hz'], 1]

# ================================================================ FT-891
def m891():
    d = json.load(open(os.path.join(HERE, 'm891.json')))
    items = [[c, n, dg, t, di, de] for c, n, dg, t, di, de in d['items']]
    groups = []
    for k in sorted(d['groups'], key=int):
        p = '%02d' % int(k)
        groups.append([p + '00', p + '99', d['groups'][k], d['groups_en'][k]])
    return dict(model='891', name='FT-891', exLen=4, items=items, groups=groups,
                nowrite=['0506'], norestore=['0506', '0507', '0508'])

# ================================================================ FT-991 / 991A
def m991():
    I = []
    def a(c, n, dg, t): I.append(['%03d' % c, n, dg, t])
    a(1, 'AGC FAST DELAY', 4, AGCD); a(2, 'AGC MID DELAY', 4, AGCD); a(3, 'AGC SLOW DELAY', 4, AGCD)
    a(4, 'HOME FUNCTION', 1, ['L', ['SCOPE', 'FUNCTION']])
    a(5, 'MY CALL INDICATION', 1, ['N', 0, 5, 1, 's'])
    a(6, 'DISPLAY COLOR', 1, ['L', ['BLUE', 'GRAY', 'GREEN', 'ORANGE', 'PURPLE', 'RED', 'SKY BLUE']])
    a(7, 'DIMMER LED', 1, ['L', ['1', '2']])
    a(8, 'DIMMER TFT', 2, ['N', 0, 15, 1, ''])
    a(9, 'BAR MTR PEAK HOLD', 1, ['L', ['OFF', '0.5 s', '1.0 s', '2.0 s']])
    a(10, 'DVS RX OUT LVL', 3, L100); a(11, 'DVS TX OUT LVL', 3, L100)
    a(12, 'KEYER TYPE', 1, KEYER); a(13, 'KEYER DOT/DASH', 1, ['L', ['NOR', 'REV']])
    a(14, 'CW WEIGHT', 2, ['N', 25, 45, 1, '', 10]); a(15, 'BEACON INTERVAL', 3, ['N', 0, 690, 1, 's'])
    a(16, 'NUMBER STYLE', 1, NUMST); a(17, 'CONTEST NUMBER', 4, ['N', 0, 9999, 1, ''])
    for i in range(5): a(18 + i, 'CW MEMORY %d' % (i + 1), 1, TXTMSG)
    a(23, 'NB WIDTH', 1, ['L', ['1 ms', '3 ms', '10 ms']]); a(24, 'NB REJECTION', 1, ['L', ['10 dB', '30 dB', '50 dB']])
    a(25, 'NB LEVEL', 2, ['N', 0, 10, 1, '']); a(26, 'BEEP LEVEL', 3, L100)
    a(28, 'GPS/232C SELECT', 1, ['L', ['GPS1', 'GPS2', '', 'RS232C']])
    a(29, '232C RATE', 1, RATE4); a(30, '232C TOT', 1, TOT)
    a(31, 'CAT RATE', 1, RATE4); a(32, 'CAT TOT', 1, TOT); a(33, 'CAT RTS', 1, ONF)
    a(34, 'MEM GROUP', 1, ONF); a(35, 'QUICK SPLIT FREQ', 3, ['S', -20, 20, 'kHz'])
    a(36, 'TX TOT', 2, ['N', 0, 30, 1, 'min']); a(37, 'MIC SCAN', 1, ONF)
    a(38, 'MIC SCAN RESUME', 1, ['L', ['PAUSE', 'TIME']]); a(39, 'REF FREQ ADJ', 3, ['S', -25, 25, ''])
    a(40, 'CLAR MODE SELECT', 1, ['L', ['RX', 'TX', 'TRX']])
    a(41, 'AM LCUT FREQ', 2, LC); a(42, 'AM LCUT SLOPE', 1, SLP); a(43, 'AM HCUT FREQ', 2, HC); a(44, 'AM HCUT SLOPE', 1, SLP)
    a(45, 'AM MIC SELECT', 1, MICR); a(46, 'AM OUT LEVEL', 3, L100); a(47, 'AM PTT SELECT', 1, PTT3)
    a(48, 'AM PORT SELECT', 1, DUSB); a(49, 'AM DATA GAIN', 3, L100)
    a(50, 'CW LCUT FREQ', 2, LC); a(51, 'CW LCUT SLOPE', 1, SLP); a(52, 'CW HCUT FREQ', 2, HC); a(53, 'CW HCUT SLOPE', 1, SLP)
    a(54, 'CW OUT LEVEL', 3, L100); a(55, 'CW AUTO MODE', 1, ['L', ['OFF', '50M', 'ON']])
    a(56, 'CW BK-IN TYPE', 1, ['L', ['SEMI', 'FULL']]); a(57, 'CW BK-IN DELAY', 4, ['N', 30, 3000, 10, 'ms'])
    a(58, 'CW WAVE SHAPE', 1, ['L', ['1 ms', '2 ms', '4 ms', '6 ms']]); a(59, 'CW FREQ DISPLAY', 1, ['L', ['FREQ', 'PITCH']])
    a(60, 'PC KEYING', 1, ['L', ['OFF', 'DAKY', 'RTS', 'DTR']]); a(61, 'QSK DELAY TIME', 1, QSK)
    a(62, 'DATA MODE', 1, ['L', ['PSK', 'OTHERS']]); a(63, 'PSK TONE', 1, ['L', ['1000 Hz', '1500 Hz', '2000 Hz']])
    a(64, 'OTHER DISP (SSB)', 5, ['S', -3000, 3000, 'Hz', 10]); a(65, 'OTHER SHIFT (SSB)', 5, ['S', -3000, 3000, 'Hz', 10])
    a(66, 'DATA LCUT FREQ', 2, LC); a(67, 'DATA LCUT SLOPE', 1, SLP); a(68, 'DATA HCUT FREQ', 2, HC); a(69, 'DATA HCUT SLOPE', 1, SLP)
    a(70, 'DATA IN SELECT', 1, MICR); a(71, 'DATA PTT SELECT', 1, PTT3); a(72, 'DATA PORT SELECT', 1, DUSB); a(73, 'DATA OUT LEVEL', 3, L100)
    a(74, 'FM MIC SELECT', 1, MICR); a(75, 'FM OUT LEVEL', 3, L100); a(76, 'FM PKT PTT SELECT', 1, PTT3)
    a(77, 'FM PKT PORT SELECT', 1, DUSB); a(78, 'FM PKT TX GAIN', 3, L100); a(79, 'FM PKT MODE', 1, ['L', ['1200', '9600']])
    a(80, 'RPT SHIFT 28MHz', 4, ['N', 0, 1000, 10, 'kHz']); a(81, 'RPT SHIFT 50MHz', 4, ['N', 0, 4000, 10, 'kHz'])
    a(82, 'RPT SHIFT 144MHz', 4, ['N', 0, 4000, 10, 'kHz']); a(83, 'RPT SHIFT 430MHz', 5, ['N', 0, 10000, 10, 'kHz'])
    a(84, 'ARS 144MHz', 1, OF); a(85, 'ARS 430MHz', 1, OF)
    a(86, 'DCS POLARITY', 1, ['L', ['Tn-Rn', 'Tn-Riv', 'Tiv-Rn', 'Tiv-Riv']])
    a(88, 'GM DISPLAY', 1, ['L', ['DISTANCE', 'STRENGTH']]); a(89, 'DISTANCE', 1, ['L', ['km', 'mile']])
    a(90, 'AMS TX MODE', 1, ['L', ['AUTO', 'MANUAL', 'DN', 'VW', 'ANALOG']]); a(91, 'STANDBY BEEP', 1, OF)
    a(92, 'RTTY LCUT FREQ', 2, LC); a(93, 'RTTY LCUT SLOPE', 1, SLP); a(94, 'RTTY HCUT FREQ', 2, HC); a(95, 'RTTY HCUT SLOPE', 1, SLP)
    a(96, 'RTTY SHIFT PORT', 1, ['L', ['SHIFT', 'DTR', 'RTS']]); a(97, 'RTTY POLARITY-R', 1, NORREV); a(98, 'RTTY POLARITY-T', 1, NORREV)
    a(99, 'RTTY OUT LEVEL', 3, L100); a(100, 'RTTY SHIFT FREQ', 1, SHIFTF); a(101, 'RTTY MARK FREQ', 1, ['L', ['1275 Hz', '2125 Hz']])
    a(102, 'SSB LCUT FREQ', 2, LC); a(103, 'SSB LCUT SLOPE', 1, SLP); a(104, 'SSB HCUT FREQ', 2, HC); a(105, 'SSB HCUT SLOPE', 1, SLP)
    a(106, 'SSB MIC SELECT', 1, MICR); a(107, 'SSB OUT LEVEL', 3, L100); a(108, 'SSB PTT SELECT', 1, PTT3)
    a(109, 'SSB PORT SELECT', 1, DUSB); a(110, 'SSB TX BPF', 1, BPF)
    a(111, 'APF WIDTH', 1, APFW); a(112, 'CONTOUR LEVEL', 3, CONTL); a(113, 'CONTOUR WIDTH', 2, ['N', 1, 11, 1, ''])
    a(114, 'IF NOTCH WIDTH', 1, NW)
    a(115, 'SCP DISPLAY MODE', 1, ['L', ['SPECTRUM', 'WATERFALL']])
    a(116, 'SCP SPAN FREQ', 2, ['L', ['50 kHz', '100 kHz', '200 kHz', '500 kHz', '1000 kHz'], 3])
    COL = ['BLUE', 'GRAY', 'GREEN', 'ORANGE', 'PURPLE', 'RED', 'SKY BLUE']
    a(117, 'SPECTRUM COLOR', 1, ['L', COL]); a(118, 'WATER FALL COLOR', 1, ['L', COL + ['MULTI']])
    n = 119
    for pre in ('PRMTRC', 'P-PRMTRC'):
        for k, eq in ((1, EQ1), (2, EQ2), (3, EQ3)):
            a(n, '%s EQ%d FREQ' % (pre, k), 2, eq); a(n + 1, '%s EQ%d LEVEL' % (pre, k), 3, EQL20); a(n + 2, '%s EQ%d BWTH' % (pre, k), 2, EQW)
            n += 3
    a(137, 'HF TX MAX POWER', 3, ['N', 5, 100, 1, 'W']); a(138, '50M TX MAX POWER', 3, ['N', 5, 100, 1, 'W'])
    a(139, '144M TX MAX POWER', 3, ['N', 5, 50, 1, 'W']); a(140, '430M TX MAX POWER', 3, ['N', 5, 50, 1, 'W'])
    a(141, 'TUNER SELECT', 1, ['L', ['OFF', 'INTERNAL', 'EXTERNAL', 'ATAS', 'LAMP']])
    a(142, 'VOX SELECT', 1, ['L', ['MIC', 'DATA']]); a(143, 'VOX GAIN', 3, L100); a(144, 'VOX DELAY', 4, ['N', 30, 3000, 10, 'ms'])
    a(145, 'ANTI VOX GAIN', 3, L100); a(146, 'DATA VOX GAIN', 3, L100); a(147, 'DATA VOX DELAY', 4, ['N', 30, 3000, 10, 'ms'])
    a(148, 'ANTI DVOX GAIN', 3, L100); a(149, 'EMERGENCY FREQ TX', 1, ONF)
    a(150, 'PRT/WIRES FREQ', 1, ['L', ['MANUAL', 'PRESET']]); a(152, 'SEARCH SETUP', 1, ['L', ['HISTORY', 'ACTIVITY']])
    a(153, 'WIRES DG-ID', 2, ['N', 0, 99, 1, ''])
    G = [['001', '003', 'AGC', 'AGC'], ['004', '009', 'Display', 'Display'], ['010', '011', 'Voice memory', 'Voice memory'],
         ['012', '022', 'Keyer CW', 'CW keyer'], ['023', '040', 'Generali / CAT', 'General / CAT'], ['041', '049', 'AM', 'AM'],
         ['050', '061', 'CW', 'CW'], ['062', '073', 'DATA', 'DATA'], ['074', '091', 'FM / C4FM', 'FM / C4FM'],
         ['092', '101', 'RTTY', 'RTTY'], ['102', '110', 'SSB', 'SSB'], ['111', '114', 'APF / Contour / Notch', 'APF / Contour / Notch'],
         ['115', '118', 'Scope', 'Scope'], ['119', '136', 'Equalizzatori', 'Equalizers'],
         ['137', '149', 'Potenza / tuner / VOX', 'Power / tuner / VOX'], ['150', '153', 'WIRES-X', 'WIRES-X']]
    return dict(model='991', name='FT-991 / FT-991A', exLen=3, items=I, groups=G,
                nowrite=['031'], norestore=['029', '030', '031', '032', '033'])

# ---------------------------------------------------- blocchi comuni (nuova serie)
def filt(p, start, tone=True):
    """AF tone (opz.), AGC delay, LCUT/HCUT: restituisce voci dal numero start"""
    out = []; n = start
    if tone:
        for nm in ('AF TREBLE GAIN', 'AF MIDDLE TONE GAIN', 'AF BASS GAIN'):
            out.append([p + '%02d' % n, nm, 3, ['S', -10, 10, '']]); n += 1
    for nm in ('AGC FAST DELAY', 'AGC MID DELAY', 'AGC SLOW DELAY'):
        out.append([p + '%02d' % n, nm, 4, AGCD]); n += 1
    for nm, dg, t in (('LCUT FREQ', 2, LC), ('LCUT SLOPE', 1, SLP), ('HCUT FREQ', 2, HC), ('HCUT SLOPE', 1, SLP)):
        out.append([p + '%02d' % n, nm, dg, t]); n += 1
    return out, n

def keyer(p, contest_digits=4, contest_min=1, start=1, extra_rear=False):
    I = []; n = start
    def a(nm, dg, t):
        nonlocal n; I.append([p + '%02d' % n, nm, dg, t]); n += 1
    if extra_rear:
        a('F KEYER TYPE', 1, KEYER); a('F KEYER DOT/DASH', 1, NORREV); a('R KEYER TYPE', 1, KEYER); a('R KEYER DOT/DASH', 1, NORREV)
    else:
        a('KEYER TYPE', 1, KEYER); a('KEYER DOT/DASH', 1, NORREV)
    a('CW WEIGHT', 2, ['N', 25, 45, 1, '', 10]); a('NUMBER STYLE', 1, NUMST)
    a('CONTEST NUMBER', contest_digits, ['N', contest_min, 10 ** contest_digits - 1, 1, ''])
    for i in range(5): a('CW MEMORY %d' % (i + 1), 1, TXTMSG)
    a('REPEAT INTERVAL', 2, ['N', 1, 60, 1, 's'])
    return I

def eqblock(p, start, lvl, bw):
    I = []; n = start
    for pre in ('PRMTRC', 'P PRMTRC'):
        for k, eq in ((1, EQ1), (2, EQ2), (3, EQ3)):
            I.append([p + '%02d' % n, '%s EQ%d FREQ' % (pre, k), 2, eq]); I.append([p + '%02d' % (n + 1), '%s EQ%d LEVEL' % (pre, k), 3, lvl])
            I.append([p + '%02d' % (n + 2), '%s EQ%d BWTH' % (pre, k), 2, bw]); n += 3
    return I

GROUPS_NEW = {
    '0101': ('Radio: SSB', 'Radio: SSB'), '0102': ('Radio: AM', 'Radio: AM'), '0103': ('Radio: FM', 'Radio: FM'),
    '0104': ('Radio: PSK / DATA', 'Radio: PSK / DATA'), '0105': ('Radio: RTTY', 'Radio: RTTY'),
    '0106': ('Codifica PSK', 'PSK enc/dec'), '0107': ('Codifica RTTY', 'RTTY enc/dec'),
    '0201': ('CW', 'CW'), '0202': ('Keyer', 'Keyer'), '0203': ('Decoder CW', 'CW decode'),
    '0301': ('Generali / CAT', 'General / CAT'), '0302': ('DSP ricezione', 'RX DSP'), '0303': ('Audio TX / EQ', 'TX audio / EQ'),
    '0304': ('TX generale', 'TX general'), '0305': ('Sintonia', 'Tuning'),
    '0401': ('Display', 'Display'), '0402': ('Scope', 'Scope'), '0403': ('Colori / display esterno', 'Colors / ext display'),
    '0404': ('Display esterno', 'External display'),
}
def groups_for(items):
    seen = []
    for it in items:
        p = it[0][:4]
        if p not in seen: seen.append(p)
    return [[p + '00', p + '99', GROUPS_NEW[p][0], GROUPS_NEW[p][1]] for p in seen]

# ================================================================ FTDX10
def mdx10():
    I = []
    def add(lst): I.extend(lst)
    def a(c, nm, dg, t): I.append([c, nm, dg, t])
    # SSB
    f, n = filt('0101', 1); add(f)
    a('010111', 'SSB OUT LEVEL', 3, L100); a('010112', 'TX BPF SEL', 1, BPF); a('010113', 'SSB MOD SOURCE', 1, MICR)
    a('010114', 'REAR SELECT', 1, DUSB); a('010115', 'RPORT GAIN', 3, L100); a('010116', 'RPTT SELECT', 1, PTT3)
    # AM
    f, n = filt('0102', 1); add(f)
    a('010211', 'AM OUT LEVEL', 3, L100); a('010212', 'TX BPF SEL', 1, BPF); a('010213', 'AM MOD SOURCE', 1, MICR)
    a('010215', 'REAR SELECT', 1, DUSB); a('010216', 'RPORT GAIN', 3, L100); a('010217', 'RPTT SELECT', 1, PTT3)
    # FM
    f, n = filt('0103', 1); add(f)
    a('010311', 'FM OUT LEVEL', 3, L100); a('010312', 'FM MOD SOURCE', 1, MICR)
    a('010314', 'REAR SELECT', 1, DUSB); a('010315', 'RPORT GAIN', 3, L100); a('010316', 'RPTT SELECT', 1, PTT3)
    a('010317', 'RPT SHIFT (28MHz)', 4, ['N', 0, 1000, 10, 'kHz']); a('010318', 'RPT SHIFT (50MHz)', 4, ['N', 0, 4000, 10, 'kHz'])
    a('010319', 'RPT', 1, ['L', ['-', 'SIMPLEX', '+']]); a('010320', 'TONE FREQ', 2, CTCSS); a('010321', 'ENC/DEC', 1, ['L', ['OFF', 'ENC', 'TSQ']])
    # PSK/DATA
    for i, nm in enumerate(('AF TREBLE GAIN', 'AF MIDDLE TONE GAIN', 'AF BASS GAIN')): a('0104%02d' % (i + 1), nm, 3, ['S', -10, 10, ''])
    for i, nm in enumerate(('AGC FAST DELAY', 'AGC MID DELAY', 'AGC SLOW DELAY')): a('0104%02d' % (i + 4), nm, 4, AGCD)
    a('010407', 'PSK TONE', 1, ['L', ['1000 Hz', '1500 Hz', '2000 Hz']]); a('010408', 'DATA SHIFT (SSB)', 4, ['N', 0, 3000, 10, 'Hz'])
    a('010409', 'LCUT FREQ', 2, LC); a('010410', 'LCUT SLOPE', 1, SLP); a('010411', 'HCUT FREQ', 2, HC); a('010412', 'HCUT SLOPE', 1, SLP)
    a('010413', 'DATA OUT LEVEL', 3, L100); a('010414', 'TX BPF SEL', 1, BPF); a('010415', 'DATA MOD SOURCE', 1, MICR)
    a('010416', 'REAR SELECT', 1, DUSB); a('010417', 'RPORT GAIN', 3, L100); a('010418', 'RPTT SELECT', 1, PTT3)
    # RTTY
    for i, nm in enumerate(('AF TREBLE GAIN', 'AF MIDDLE TONE GAIN', 'AF BASS GAIN')): a('0105%02d' % (i + 1), nm, 3, ['S', -10, 10, ''])
    for i, nm in enumerate(('AGC FAST DELAY', 'AGC MID DELAY', 'AGC SLOW DELAY')): a('0105%02d' % (i + 4), nm, 4, AGCD)
    a('010507', 'POLARITY-RX', 1, NORREV); a('010508', 'POLARITY-TX', 1, NORREV)
    a('010509', 'LCUT FREQ', 2, LC); a('010510', 'LCUT SLOPE', 1, SLP); a('010511', 'HCUT FREQ', 2, HC); a('010512', 'HCUT SLOPE', 1, SLP)
    a('010513', 'RTTY OUT LEVEL', 3, L100); a('010514', 'SHIFT PORT', 1, ['L', ['SHIFT', 'DTR', 'RTS']])
    a('010515', 'MARK FREQUENCY', 1, MARK12); a('010516', 'SHIFT FREQUENCY', 1, SHIFTF)
    # PSK / RTTY enc-dec
    a('010601', 'PSK MODE', 1, ['L', ['BPSK', 'QPSK']]); a('010602', 'DECODE AFC RANGE', 1, ['L', ['8 Hz', '15 Hz', '30 Hz']])
    a('010603', 'QPSK POLARITY RX', 1, NORREV); a('010604', 'QPSK POLARITY TX', 1, NORREV); a('010605', 'PSK TX LEVEL', 3, L100)
    a('010701', 'RX USOS', 1, ONF); a('010702', 'TX USOS', 1, ONF); a('010703', 'RX NEW LINE CODE', 1, ['L', ['CR/LF/CR+LF', 'CR+LF']])
    a('010704', 'TX AUTO CR+LF', 1, ONF); a('010705', 'TX DIDDLE', 1, ['L', ['OFF', 'BLANK', 'LTRS']]); a('010706', 'BAUDOT CODE', 1, ['L', ['CCITT', 'US']])
    # CW
    f, n = filt('0201', 1); add(f)
    a('020111', 'CW OUT LEVEL', 3, L100); a('020112', 'CW AUTO MODE', 1, ['L', ['OFF', '50M', 'ON']]); a('020113', 'CW BK-IN TYPE', 1, ['L', ['SEMI', 'FULL']])
    a('020114', 'CW WAVE SHAPE', 1, ['L', ['1 ms', '2 ms', '4 ms', '6 ms']]); a('020115', 'CW FREQ DISPLAY', 1, ['L', ['DIRECT FREQ', 'PITCH OFFSET']])
    a('020116', 'PC KEYING', 1, ['L', ['OFF', 'DAKY', 'RTS', 'DTR']]); a('020117', 'QSK DELAY TIME', 1, QSK); a('020118', 'CW INDICATOR', 1, OF)
    add(keyer('0202', 4, 1))
    a('020301', 'CW DECODE BW', 1, ['L', ['25 Hz', '50 Hz', '100 Hz', '250 Hz']])
    # GENERAL
    a('030101', 'NB WIDTH', 1, ['L', ['1 ms', '3 ms', '10 ms']]); a('030102', 'NB REJECTION', 1, ['L', ['10 dB', '30 dB', '50 dB']])
    a('030103', 'BEEP LEVEL', 3, L100); a('030104', 'RF/SQL VR', 1, ['L', ['RF', 'SQL']]); a('030105', 'TUNER SELECT', 1, ['L', ['INT', 'EXT1', 'EXT2', 'EXT3']])
    a('030106', '232C RATE', 1, RATE4); a('030107', '232C TIME OUT TIMER', 1, TOT); a('030108', 'CAT RATE', 1, RATE4)
    a('030109', 'CAT TIME OUT TIMER', 1, TOT); a('030110', 'CAT RTS', 1, ONF); a('030111', 'QMB CH', 1, ['L', ['5 ch', '10 ch']])
    a('030112', 'MEM GROUP', 1, ONF); a('030113', 'QUICK SPLIT INPUT', 1, ONF); a('030114', 'QUICK SPLIT FREQ', 3, ['S', -20, 20, 'kHz'])
    a('030115', 'SPLIT FREQ DISPLAY', 1, ['L', ['FREQ', 'DELTA']]); a('030116', 'TX TIME OUT TIMER', 2, ['N', 0, 30, 1, 'min'])
    a('030117', 'MIC SCAN', 1, ONF); a('030118', 'MIC SCAN RESUME', 1, ['L', ['PAUSE', 'TIME']]); a('030119', 'REF FREQ ADJ', 3, ['S', -25, 25, ''])
    # RX DSP
    a('030201', 'APF WIDTH', 1, APFW); a('030202', 'CONTOUR LEVEL', 3, CONTL); a('030203', 'CONTOUR WIDTH', 2, ['N', 1, 11, 1, '']); a('030204', 'IF NOTCH WIDTH', 1, NW)
    # TX audio
    a('030301', 'AMC RELEASE TIME', 1, ['L', ['FAST', 'MID', 'SLOW']]); add(eqblock('0303', 2, EQL20, EQW))
    # TX general
    a('030401', 'HF MAX POWER', 3, ['N', 5, 100, 1, 'W']); a('030402', '50M MAX POWER', 3, ['N', 5, 100, 1, 'W'])
    a('030403', '70M MAX POWER', 3, ['N', 5, 50, 1, 'W']); a('030404', 'AM MAX POWER', 3, ['N', 5, 25, 1, 'W'])
    a('030405', 'VOX SELECT', 1, ['L', ['MIC', 'DATA']]); a('030406', 'DATA VOX GAIN', 3, L100); a('030407', 'EMERGENCY FREQ TX', 1, ONF)
    # tuning
    a('030501', 'SSB/CW DIAL STEP', 1, ['L', ['5 Hz', '10 Hz']]); a('030502', 'RTTY/PSK DIAL STEP', 1, ['L', ['5 Hz', '10 Hz']])
    a('030503', 'CH STEP', 1, ['L', ['1 kHz', '2.5 kHz', '5 kHz', '10 kHz']])
    a('030504', 'AM CH STEP', 1, ['L', ['2.5 kHz', '5 kHz', '9 kHz', '10 kHz', '12.5 kHz', '25 kHz']])
    a('030505', 'FM CH STEP', 1, ['L', ['5 kHz', '6.25 kHz', '10 kHz', '12.5 kHz', '20 kHz', '25 kHz']])
    a('030506', 'MAIN STEPS PER REV.', 1, ['L', ['250', '500', '1000']]); a('030507', 'MPVD STEPS PER REV.', 1, ['L', ['250', '500']])
    # display / scope
    a('040102', 'MY CALL TIME', 1, ['L', ['OFF', '0.5 s', '1 s', '2 s', '3 s', '5 s']]); a('040103', 'SCREEN SAVER', 1, ['L', ['OFF', '15 min', '30 min', '60 min']])
    a('040104', 'DIMMER LED', 2, ['N', 0, 20, 1, '']); a('040105', 'MOUSE POINTER SPEED', 2, ['N', 0, 20, 1, ''])
    a('040201', 'RBW', 1, ['L', ['HIGH', 'MID', 'LOW']]); a('040202', 'SCOPE CTR', 1, ['L', ['FILTER', 'CARRIER POINT']])
    a('040203', '2D DISP SENSITIVITY', 1, ['L', ['NORMAL', 'HI']]); a('040204', '3DSS DISP SENSITIVITY', 1, ['L', ['NORMAL', 'HI']])
    a('040301', 'EXT DISPLAY', 1, ONF); a('040302', 'PIXEL', 1, ['L', ['800x480', '800x600']])
    G = groups_for(I)
    for g in G:
        if g[0].startswith('0403'): g[2], g[3] = 'Display esterno', 'External display'
    return dict(model='dx10', name='FTDX10', exLen=6, items=I, groups=G,
                nowrite=['030108'], norestore=['030106', '030107', '030108', '030109', '030110'])

# ================================================================ FTDX101D / MP
def mdx101():
    I = []
    def add(lst): I.extend(lst)
    def a(c, nm, dg, t): I.append([c, nm, dg, t])
    OUTSEL = ['L', ['MAIN', 'SUB']]
    def head(p):
        f, n = filt(p, 1, tone=False); add(f); return n
    head('0101'); a('010108', 'SSB OUT SELECT', 1, OUTSEL); a('010109', 'SSB OUT LEVEL', 3, L100); a('010110', 'TX BPF SEL', 1, BPF)
    a('010111', 'SSB MOD SOURCE', 1, MICR); a('010112', 'REAR SELECT', 1, DUSB); a('010113', 'RPORT GAIN', 3, L100); a('010114', 'RPTT SELECT', 1, PTT3)
    head('0102'); a('010208', 'AM OUT SELECT', 1, OUTSEL); a('010209', 'AM OUT LEVEL', 3, L100); a('010210', 'TX BPF SEL', 1, BPF)
    a('010211', 'AM MOD SOURCE', 1, MICR); a('010213', 'REAR SELECT', 1, DUSB); a('010214', 'RPORT GAIN', 3, L100); a('010215', 'RPTT SELECT', 1, PTT3)
    head('0103'); a('010308', 'FM OUT SELECT', 1, OUTSEL); a('010309', 'FM OUT LEVEL', 3, L100); a('010310', 'FM MOD SOURCE', 1, MICR)
    a('010312', 'REAR SELECT', 1, DUSB); a('010313', 'RPORT GAIN', 3, L100); a('010314', 'RPTT SELECT', 1, PTT3)
    a('010315', 'RPT SHIFT (28MHz)', 4, ['N', 0, 1000, 10, 'kHz']); a('010316', 'RPT SHIFT (50MHz)', 4, ['N', 0, 4000, 10, 'kHz'])
    for i, nm in enumerate(('AGC FAST DELAY', 'AGC MID DELAY', 'AGC SLOW DELAY')): a('0104%02d' % (i + 1), nm, 4, AGCD)
    a('010404', 'DATA MODE', 1, ['L', ['PSK', 'OTHERS']]); a('010405', 'OTHER SHIFT (SSB)', 4, ['N', 0, 3000, 10, 'Hz'])
    a('010406', 'LCUT FREQ', 2, LC); a('010407', 'LCUT SLOPE', 1, SLP); a('010408', 'HCUT FREQ', 2, HC); a('010409', 'HCUT SLOPE', 1, SLP)
    a('010410', 'DATA OUT SELECT', 1, OUTSEL); a('010411', 'DATA OUT LEVEL', 3, L100); a('010412', 'TX BPF SEL', 1, BPF)
    a('010413', 'DATA MOD SOURCE', 1, MICR); a('010414', 'REAR SELECT', 1, DUSB); a('010415', 'RPORT GAIN', 3, L100); a('010416', 'RPTT SELECT', 1, PTT3)
    for i, nm in enumerate(('AGC FAST DELAY', 'AGC MID DELAY', 'AGC SLOW DELAY')): a('0105%02d' % (i + 1), nm, 4, AGCD)
    a('010504', 'POLARITY-RX', 1, NORREV); a('010505', 'POLARITY-TX', 1, NORREV)
    a('010506', 'LCUT FREQ', 2, LC); a('010507', 'LCUT SLOPE', 1, SLP); a('010508', 'HCUT FREQ', 2, HC); a('010509', 'HCUT SLOPE', 1, SLP)
    a('010510', 'DATA OUT SELECT', 1, OUTSEL); a('010511', 'RTTY OUT LEVEL', 3, L100); a('010512', 'SHIFT PORT', 1, ['L', ['SHIFT', 'DTR', 'RTS']])
    a('010513', 'MARK FREQUENCY', 1, MARK12); a('010514', 'SHIFT FREQUENCY', 1, SHIFTF)
    a('010601', 'PSK MODE', 1, ['L', ['BPSK', 'QPSK']]); a('010602', 'DECODE AFC RANGE', 1, ['L', ['8 Hz', '15 Hz', '30 Hz']])
    a('010603', 'QPSK POLARITY RX', 1, NORREV); a('010604', 'QPSK POLARITY TX', 1, NORREV); a('010605', 'QPSK TX LEVEL', 3, L100)
    a('010701', 'RX USOS', 1, ONF); a('010702', 'TX USOS', 1, ONF); a('010703', 'RX NEW LINE CODE', 1, ['L', ['CR/LF/CR+LF', 'CR+LF']])
    a('010704', 'TX AUTO CR+LF', 1, ONF); a('010705', 'TX DIDDLE', 1, ['L', ['OFF', 'BLANK', 'LTRS']]); a('010706', 'BAUDOT CODE', 1, ['L', ['CCITT', 'US']])
    head('0201'); a('020108', 'CW OUT SELECT', 1, OUTSEL); a('020109', 'CW OUT LEVEL', 3, L100); a('020110', 'CW AUTO MODE', 1, ['L', ['OFF', '50M', 'ON']])
    a('020111', 'CW BK-IN TYPE', 1, ['L', ['SEMI', 'FULL']]); a('020112', 'CW BK-IN DELAY', 4, ['N', 30, 3000, 10, 'ms'])
    a('020113', 'CW WAVE SHAPE', 1, ['L', ['1 ms', '2 ms', '4 ms', '6 ms']]); a('020114', 'CW FREQ DISPLAY', 1, ['L', ['DIRECT FREQ', 'PITCH OFFSET']])
    a('020115', 'PC KEYING', 1, ['L', ['OFF', 'DAKY', 'RTS', 'DTR']]); a('020116', 'QSK DELAY TIME', 1, QSK); a('020117', 'CW INDICATOR', 1, OF)
    add(keyer('0202', 3, 1, extra_rear=True))
    a('020301', 'CW DECODE BW', 1, ['L', ['25 Hz', '50 Hz', '100 Hz', '250 Hz']])
    a('030101', 'DECODE RX SELECT', 1, OUTSEL); a('030102', 'HEADPHONE MIX', 1, ['L', ['SEPARATE', 'COMBINE-1', 'COMBINE-2']])
    a('030103', 'ANT3 SELECT', 1, ['L', ['TRX', 'RX ANT']]); a('030104', 'NB WIDTH', 1, ['L', ['1 ms', '3 ms', '10 ms']])
    a('030105', 'NB REJECTION', 1, ['L', ['10 dB', '30 dB', '50 dB']]); a('030106', 'BEEP LEVEL', 3, L100); a('030107', 'RF/SQL VR', 1, ['L', ['RF', 'SQL']])
    a('030108', 'TUNER/232C SELECT', 1, ['L', ['TUNER', 'RS232C']]); a('030109', '232C RATE', 1, RATE4); a('030110', '232C TIME OUT TIMER', 1, TOT)
    a('030111', 'CAT RATE', 1, RATE4); a('030112', 'CAT TIME OUT TIMER', 1, TOT); a('030113', 'CAT RTS', 1, ONF)
    a('030114', 'QMB CH', 1, ['L', ['5 ch', '10 ch']]); a('030115', 'MEM GROUP', 1, ONF); a('030116', 'QUICK SPLIT INPUT', 1, ONF)
    a('030117', 'QUICK SPLIT FREQ', 3, ['S', -20, 20, 'kHz']); a('030118', 'TX TIME OUT TIMER', 2, ['N', 0, 30, 1, 'min'])
    a('030119', 'MIC SCAN', 1, ONF); a('030120', 'MIC SCAN RESUME', 1, ['L', ['PAUSE', 'TIME']]); a('030121', 'REF FREQ ADJ', 3, ['S', -25, 25, ''])
    a('030122', 'CS DIAL', 2, ['L', ['RF POWER', 'MONI LEVEL', 'DNR LEVEL', 'NB LEVEL', 'VOX GAIN', 'VOX DELAY', 'ANTI VOX', 'STEP DIAL', 'MEM CH', 'GROUP', 'R.FIL']])
    a('030201', 'APF WIDTH', 1, APFW); a('030202', 'CONTOUR LEVEL', 3, CONTL); a('030203', 'CONTOUR WIDTH', 2, ['N', 1, 11, 1, ''])
    a('030204', 'DNR LEVEL', 2, ['N', 1, 15, 1, '']); a('030205', 'IF NOTCH WIDTH', 1, NW)
    a('030301', 'PROC TYPE', 1, ['L', ['COMP', 'AMC']]); a('030302', 'AMC RELEASE TIME', 1, ['L', ['FAST', 'MID', 'SLOW']]); add(eqblock('0303', 3, EQL10, EQW))
    a('030401', 'HF MAX POWER', 3, ['N', 5, 200, 1, 'W']); a('030402', '50M MAX POWER', 3, ['N', 5, 200, 1, 'W'])
    a('030403', '70M MAX POWER', 3, ['N', 5, 50, 1, 'W']); a('030404', 'AM MAX POWER', 3, ['N', 5, 50, 1, 'W'])
    a('030405', 'VOX SELECT', 1, ['L', ['MIC', 'DATA']]); a('030406', 'DATA VOX GAIN', 3, L100); a('030407', 'EMERGENCY FREQ TX', 1, ONF)
    a('030501', 'SSB/CW DIAL STEP', 1, ['L', ['5 Hz', '10 Hz']]); a('030502', 'RTTY/PSK DIAL STEP', 1, ['L', ['5 Hz', '10 Hz']])
    a('030503', 'CH STEP', 1, ['L', ['1 kHz', '2.5 kHz', '5 kHz']])
    a('030504', 'AM CH STEP', 1, ['L', ['2.5 kHz', '5 kHz', '9 kHz', '10 kHz', '12.5 kHz', '25 kHz']])
    a('030505', 'FM CH STEP', 1, ['L', ['5 kHz', '6.25 kHz', '10 kHz', '12.5 kHz', '20 kHz', '25 kHz']])
    a('030506', 'MAIN STEPS PER REV.', 1, ['L', ['250', '500', '1000']]); a('030507', 'MPVD STEPS PER REV.', 1, ['L', ['250', '500']])
    return dict(model='dx101', name='FTDX101D / FTDX101MP', exLen=6, items=I, groups=groups_for(I),
                nowrite=['030111'], norestore=['030108', '030109', '030110', '030111', '030112', '030113'])

# ================================================================ FT-710
def m710():
    I = []
    def add(lst): I.extend(lst)
    def a(c, nm, dg, t): I.append([c, nm, dg, t])
    MOD4 = ['L', ['MIC', 'USB', 'REAR', 'AUTO']]
    RPTT = ['L', ['OFF', 'RTS', 'DTR', 'DAKY']]
    def base(p):
        f, n = filt(p, 1, tone=True)
        for it in f[:3]: it[3] = ['S', -20, 10, '']
        add(f); a(p + '11', 'USB OUT LEVEL', 3, L100); a(p + '12', 'REAR OUT LEVEL', 3, L100)
    base('0101'); a('010113', 'TX BPF SEL', 1, BPF); a('010114', 'MOD SOURCE', 1, MOD4); a('010115', 'USB MOD GAIN', 3, L100)
    a('010116', 'REAR MOD GAIN', 3, L100); a('010117', 'RPTT SELECT', 1, RPTT); a('010118', 'NAR WIDTH', 2, ['N', 0, 22, 1, '#'])
    a('010119', 'CW AUTO MODE', 1, ['L', ['OFF', '50M', 'ON']])
    base('0102'); a('010213', 'TX BPF SEL', 1, BPF); a('010214', 'MOD SOURCE', 1, MOD4); a('010215', 'USB MOD GAIN', 3, L100)
    a('010216', 'REAR MOD GAIN', 3, L100); a('010217', 'RPTT SELECT', 1, RPTT)
    base('0103'); a('010313', 'MOD SOURCE', 1, MOD4); a('010314', 'USB MOD GAIN', 3, L100); a('010315', 'REAR MOD GAIN', 3, L100)
    a('010316', 'RPTT SELECT', 1, RPTT); a('010317', 'RPT SHIFT', 1, ['L', ['-', 'SIMPLEX', '+']])
    a('010318', 'RPT SHIFT (28MHz)', 4, ['N', 0, 1000, 10, 'kHz']); a('010319', 'RPT SHIFT (50MHz)', 4, ['N', 0, 4000, 10, 'kHz'])
    a('010320', 'ENC/DEC', 1, ['L', ['OFF', 'ENC', 'TSQ']]); a('010321', 'TONE FREQ', 2, CTCSS)
    base('0104'); a('010413', 'TX BPF SEL', 1, BPF); a('010414', 'MOD SOURCE', 1, MOD4); a('010415', 'USB MOD GAIN', 3, L100)
    a('010416', 'REAR MOD GAIN', 3, L100); a('010417', 'RPTT SELECT', 1, RPTT); a('010418', 'NAR WIDTH', 2, ['N', 0, 20, 1, '#'])
    a('010419', 'PSK TONE', 1, ['L', ['1000 Hz', '1500 Hz', '2000 Hz']]); a('010420', 'DATA SHIFT (SSB)', 4, ['N', 0, 3000, 10, 'Hz'])
    base('0105'); a('010513', 'RPTT SELECT', 1, RPTT); a('010514', 'NAR WIDTH', 2, ['N', 0, 20, 1, '#'])
    a('010515', 'MARK FREQUENCY', 1, MARK12); a('010516', 'SHIFT FREQUENCY', 1, SHIFTF); a('010517', 'POLARITY-TX', 1, NORREV)
    base('0201'); a('020113', 'RPTT SELECT', 1, RPTT); a('020114', 'NAR WIDTH', 2, ['N', 0, 20, 1, '#'])
    a('020115', 'PC KEYING', 1, RPTT); a('020116', 'CW BK-IN TYPE', 1, ['L', ['SEMI', 'FULL']])
    a('020117', 'CW WAVE SHAPE', 1, ['L', ['4 ms', '6 ms', '8 ms']]); a('020118', 'CW FREQ DISPLAY', 1, ['L', ['DIRECT FREQ', 'PITCH OFFSET']])
    a('020119', 'QSK DELAY TIME', 1, QSK); a('020120', 'CW INDICATOR', 1, OF)
    add(keyer('0202', 4, 1))
    a('030101', 'BEEP LEVEL', 3, L100); a('030102', 'RF/SQL VR', 1, ['L', ['RF', 'SQL', 'SQL (FM)']])
    a('030103', 'TUN/LIN PORT SELECT', 1, ['L', ['EXT-TUNER', 'LINEAR', 'CAT-3', 'GPO']])
    a('030104', 'TUNER TYPE SELECT', 1, ['L', ['INT', 'INT (FAST)', 'EXT', 'ATAS']])
    a('030105', 'CAT-1 RATE', 1, RATE5); a('030106', 'CAT-1 TIME OUT TIMER', 1, TOT); a('030107', 'CAT-1 CAT-3 STOP BIT', 1, ['L', ['1 bit', '2 bit']])
    a('030108', 'CAT-2 RATE', 1, RATE5); a('030109', 'CAT-2 TIME OUT TIMER', 1, TOT); a('030110', 'CAT-3 RATE', 1, RATE5)
    a('030111', 'CAT-3 TIME OUT TIMER', 1, TOT); a('030112', 'QMB CH', 1, ['L', ['5 ch', '10 ch']]); a('030113', 'BAND STACK', 1, OF)
    a('030114', 'MEM GROUP', 1, OF); a('030115', 'TX TIME OUT TIMER', 2, ['N', 0, 30, 1, 'min']); a('030116', 'MIC SCAN', 1, OF)
    a('030117', 'MIC SCAN RESUME', 1, ['L', ['PAUSE', 'TIME']]); a('030118', 'REF FREQ ADJ', 3, ['S', -25, 25, ''])
    a('030126', 'SCU-LAN10', 1, OF)
    a('030201', 'IF NOTCH WIDTH', 1, NW); a('030202', 'NB REJECTION', 1, ['L', ['LOW', 'MID', 'HIGH']])
    a('030203', 'NB WIDTH', 1, ['L', ['NARROW', 'MEDIUM', 'WIDE']]); a('030204', 'APF WIDTH', 1, APFW)
    a('030205', 'CONTOUR LEVEL', 3, CONTL); a('030206', 'CONTOUR WIDTH', 2, ['N', 1, 11, 1, ''])
    a('030301', 'AMC RELEASE TIME', 1, ['L', ['FAST', 'MID', 'SLOW']]); add(eqblock('0303', 2, EQL20, EQW0))
    a('030401', 'HF MAX POWER', 3, ['N', 5, 100, 1, 'W']); a('030402', '50M MAX POWER', 3, ['N', 5, 100, 1, 'W'])
    a('030403', '70M MAX POWER', 3, ['N', 5, 50, 1, 'W']); a('030404', 'AM MAX POWER', 3, ['N', 5, 25, 1, 'W'])
    a('030405', 'VOX SELECT', 1, ['L', ['MIC', 'USB', 'REAR']]); a('030406', 'EMERGENCY FREQ TX', 1, OF)
    a('030407', 'TX INHIBIT', 1, OF); a('030408', 'METER DETECTOR', 1, ['L', ['AVERAGE', 'PEAK']])
    a('030501', 'SSB/CW DIAL STEP', 1, ['L', ['5 Hz', '10 Hz', '20 Hz']]); a('030502', 'RTTY/PSK DIAL STEP', 1, ['L', ['5 Hz', '10 Hz', '20 Hz']])
    a('030503', 'CH STEP', 1, ['L', ['1 kHz', '2.5 kHz', '5 kHz', '10 kHz']])
    a('030504', 'AM CH STEP', 1, ['L', ['2.5 kHz', '5 kHz', '9 kHz', '10 kHz', '12.5 kHz', '25 kHz']])
    a('030505', 'FM CH STEP', 1, ['L', ['5 kHz', '6.25 kHz', '10 kHz', '12.5 kHz', '20 kHz', '25 kHz']])
    a('030506', 'MAIN STEPS PER REV.', 1, ['L', ['50', '100', '200']])
    a('040102', 'MY CALL TIME', 1, ['N', 0, 5, 1, 's']); a('040103', 'POP-UP TIME', 1, ['L', ['FAST', 'MID', 'SLOW']])
    a('040104', 'SCREEN SAVER', 1, ['L', ['OFF', '15 min', '30 min', '60 min']]); a('040105', 'DIMMER LED', 2, ['N', 0, 20, 1, ''])
    a('040106', 'MOUSE POINTER SPEED', 2, ['N', 0, 20, 1, ''])
    a('040201', 'RBW', 1, ['L', ['HIGH', 'MID', 'LOW']]); a('040202', 'SCOPE CTR', 1, ['L', ['FILTER', 'CARRIER POINT']])
    a('040203', '2D DISP SENSITIVITY', 1, ['L', ['NORMAL', 'HI']]); a('040204', '3DSS DISP SENSITIVITY', 1, ['L', ['NORMAL', 'HI']])
    VMI = ['L', ['BLUE', 'GREEN', 'WHITE', 'NONE']]
    a('040301', 'VMI COLOR VFO-A', 1, VMI); a('040302', 'VMI COLOR VFO-B', 1, VMI); a('040303', 'VMI COLOR MEMORY', 1, VMI)
    a('040304', 'VMI COLOR CLAR', 1, ['L', ['RED', 'NONE']])
    a('040401', 'EXT DISPLAY', 1, OF); a('040402', 'PIXEL', 1, ['L', ['800x480', '800x600']])
    G = groups_for(I)
    for g in G:
        if g[0].startswith('0403'): g[2], g[3] = 'Colori VMI', 'VMI colors'
    return dict(model='710', name='FT-710', exLen=6, items=I, groups=G,
                nowrite=['030105'], norestore=['030105', '030106', '030107', '030108', '030109', '030110', '030111', '030126'])

# ---------------------------------------------------------------- verifica
def enc_len(t, v, dg):
    if t[0] == 'S': return 1 + len(str(abs(v)).zfill(dg - 1))
    return len(str(v).zfill(dg))

def check(m):
    bad = 0; seen = set()
    for it in m['items']:
        c, nm, dg, t = it[:4]
        if len(c) != m['exLen'] or not c.isdigit(): print('codice', m['model'], c); bad += 1
        if c in seen: print('doppio', m['model'], c); bad += 1
        seen.add(c)
        if t[0] == 'L': lo = t[2] if len(t) > 2 else 0; hi = lo + len(t[1]) - 1
        elif t[0] == 'F': lo, hi = 0, t[1]
        else: lo, hi = t[1], t[2]
        for v in (lo, hi):
            if enc_len(t, v, dg) != dg: print('cifre', m['model'], c, nm, v, dg); bad += 1
        if not any(g[0] <= c <= g[1] for g in m['groups']): print('senza gruppo', m['model'], c); bad += 1
    return bad

def cstr(x):
    return '"' + str(x).replace('\\', '\\\\').replace('"', '\\"') + '"'

def c_tables(models):
    """menus_c.h: le stesse tabelle come strutture C, per lo schermo del Tab5 (YaesuTab)"""
    out = ['// ============================================================================',
           '//  menus_c.h  -  YaesuTab  -  IU1OLR',
           '//  GENERATO da tools/gen_menus.py --c : non modificare a mano.',
           '//  Tabelle del menu (EX) per modello, come strutture C (pagina MENU RADIO).',
           '//  Tipo L: a=base b=numero opzioni (opts separate da |)',
           '//  Tipo N: a=min b=max c=passo d=divisore   Tipo S: a=min b=max c=passo (con segno)',
           '//  Tipo F: a=codice max b=base c=passo (00 = OFF)',
           '// ============================================================================',
           '#pragma once',
           'struct MItem { const char *code, *name; uint8_t dig; char t; int32_t a, b, c; int16_t d; const char *opts, *unit, *dIt, *dEn; };',
           'struct MGroup { const char *lo, *hi, *it, *en; };',
           'struct MModel { const char *key; const MItem *items; int n; const MGroup *groups; int ng; };', '']
    for m in models:
        K = m['model'].upper()
        out.append('static const MItem MI_%s[] = {' % K)
        for it in m['items']:
            c, nm, dg, t = it[:4]
            di = it[4] if len(it) > 4 else ''; de = it[5] if len(it) > 5 else ''
            a = b = cc = 0; d = 0; opts = ''; unit = ''
            if t[0] == 'L': a = t[2] if len(t) > 2 else 0; b = len(t[1]); opts = '|'.join(t[1])
            elif t[0] == 'N': a, b, cc = t[1], t[2], t[3]; unit = t[4]; d = t[5] if len(t) > 5 else 0
            elif t[0] == 'S': a, b = t[1], t[2]; unit = t[3]; cc = t[4] if len(t) > 4 else 1
            elif t[0] == 'F': a, b, cc = t[1], t[2], t[3]; unit = t[4]
            out.append('  {%s, %s, %d, \'%s\', %d, %d, %d, %d, %s, %s, %s, %s},' % (
                cstr(c), cstr(nm), dg, t[0], a, b, cc, d, cstr(opts), cstr(unit), cstr(di), cstr(de)))
        out.append('};')
        out.append('static const MGroup MG_%s[] = {' % K)
        for g in m['groups']:
            out.append('  {%s, %s, %s, %s},' % (cstr(g[0]), cstr(g[1]), cstr(g[2]), cstr(g[3])))
        out.append('};')
    out.append('static const MModel MMODELS[] = {')
    for m in models:
        K = m['model'].upper()
        out.append('  {%s, MI_%s, %d, MG_%s, %d},' % (cstr(m['model']), K, len(m['items']), K, len(m['groups'])))
    out.append('};')
    out.append('#define N_MMODELS %d' % len(models))
    return '\n'.join(out) + '\n'

def main():
    models = [m891(), m991(), mdx10(), mdx101(), m710()]
    total = 0
    out = ['// ============================================================================',
           '//  menus.h  -  YaesuAdv  -  IU1OLR',
           '//  GENERATO da tools/gen_menus.py: non modificare a mano.',
           '//  Tabelle del menu (EX) per modello, in JSON, servite come /menu.js?m=<modello>',
           '// ============================================================================',
           '#pragma once', '']
    for m in models:
        b = check(m); total += b
        print('%-6s %3d voci, %2d gruppi, errori %d' % (m['model'], len(m['items']), len(m['groups']), b))
        js = json.dumps(m, separators=(',', ':'), ensure_ascii=False)
        assert ')MENU"' not in js
        out.append('static const char MENU_%s[] PROGMEM = R"MENU(MENUDEF=%s;)MENU";' % (m['model'].upper(), js))
        out.append('')
    if total: sys.exit('ERRORI: %d' % total)
    open(os.path.join(HERE, '..', 'menus.h'), 'w').write('\n'.join(out))
    if '--c' in sys.argv:
        open(os.path.join(HERE, '..', 'menus_c.h'), 'w').write(c_tables(models))
        print('menus_c.h scritto')
    print('menus.h scritto')

if __name__ == '__main__':
    main()
