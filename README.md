# RP2350 Coolant Sensor

Jednoduchý snímač teploty chladiacej kvapaliny postavený na doske **Waveshare RP2350-One** a 10 kΩ NTC termistore Barrow. Doska odosiela teplotu cez USB sériový port vo formáte JSON. Údaj je určený pre upravený plugin **Fan Control** a následné zobrazenie v **AIDA64**.

> **Stav projektu:** Tento zdrojový kód zodpovedá dodanému súboru firmvéru. Čítanie teploty vo Fan Control a zobrazenie v AIDA64 bolo overené v používateľovej zostave. Samostatný test detekcie nestability a zostavenie tejto revízie v čistom prostredí zatiaľ nie sú potvrdené.

## Funkcie

- Meranie 10 kΩ NTC termistora cez ADC vstup **GP29 (ADC3)**.
- Priemerovanie 20 ADC odčítaní na jedno meranie.
- Nový údaj sa odosiela približne každých 1,2 sekundy (20 odčítaní s 10 ms odstupom a následná 1 s pauza).
- Výpočet teploty Beta rovnicou s koeficientom **3950 K**.
- USB sériový výstup JSON pri rýchlosti **9600 baud**.
- Integrovaná RGB LED dosky ovládaná pinom **GP16**.
- Signalizácia bežnej teploty, zvýšenej teploty, chyby a detegovanej nestability.

## Hardvér

| Komponent | Použitie |
|---|---|
| Waveshare RP2350-One (RP2350A) | Riadiaca doska |
| Barrow 10 kΩ NTC (TCWD-V1 / TCWDL-V1) | Teplotný snímač |
| Rezistor 10 kΩ, nameraný 10,00 kΩ | Pevný rezistor v deličke napätia |

### Zapojenie

- Jeden vývod NTC pripojiť na **3V3**.
- Druhý vývod NTC pripojiť na merací bod **GP29**.
- Pevný rezistor 10 kΩ pripojiť medzi **GP29** a **GND**.
- Integrovaná RGB LED je ovládaná cez **GP16**; externá LED nie je potrebná.

NTC termistor nemá polaritu. Podrobná schéma a kontrola zapojenia sú v [docs/ZAPOJENIE.md](docs/ZAPOJENIE.md).

## Výpočet teploty

Nastavenia použité vo firmvéri:

| Parameter | Hodnota |
|---|---:|
| ADC rozlíšenie | 12 bitov (0–4095) |
| Pevný rezistor | 10 000 Ω |
| Nominálny odpor NTC | 10 000 Ω |
| Nominálna teplota | 25 °C |
| Beta koeficient | 3950 K |
| Korekčný offset | 0 °C |

Pre zapojenie, kde je NTC medzi 3V3 a GP29 a pevný rezistor medzi GP29 a GND:

~~~text
Rntc = 10000 * (4095.0 / ADC - 1.0)
~~~

## LED signalizácia

Jas LED je nastavený na **40/255** (približne 16 %) a zostáva zámerne nízky.

| Farba | Význam |
|---|---|
| Modrá | Štart zariadenia, približne 1 sekundu |
| Zelená | Platná teplota do 40 °C vrátane |
| Oranžová | Teplota nad 40 °C |
| Červená | Chyba merania alebo neplatná teplota |
| Fialová | Detegovaná nestabilita merania |

Detekcia nestability porovnáva aktuálnu teplotu s predchádzajúcou:

- Zmena **väčšia než 1,5 °C** v dvoch po sebe idúcich meraniach aktivuje fialovú LED.
- Tri stabilné merania po sebe nestabilitu zrušia.
- Chyba snímača má prednosť a rozsvieti červenú LED.

Hranica je v zdrojovom kóde striktne **> 1.5**, nie **>= 1.5**. Nestabilita má pri signalizácii prednosť pred oranžovou výstrahou.

## Sériový protokol

Firmvér používa USB sériový port s nastavením **9600 baud** a odosiela jeden JSON objekt na riadok:

~~~json
{"temp2":25.87}
~~~

Kľúč **temp2** je názov kanála očakávaný upraveným pluginom Fan Control. Pri chybe merania firmvér odošle núdzovú hodnotu:

~~~json
{"temp2":100.0}
~~~

Táto núdzová hodnota nie je skutočná teplota; chyba je signalizovaná červenou LED. Vo Fan Control treba overiť, že použitá krivka ventilátorov alebo iná ochranná konfigurácia reaguje na hodnotu 100 °C bezpečným spôsobom.

## Nahratie firmvéru

Projekt bol konfigurovaný v Arduino IDE s nasledujúcimi nastaveniami:

- Board platform: **Raspberry Pi Pico/RP2040/RP2350 (Arduino-Pico) by Earle F. Philhower**, verzia **6.4.0**
- Board: **Generic RP2350**
- CPU Architecture: **ARM**
- Chip Variant: **RP2350A**
- Flash Size: **4MB (no FS)**
- USB Stack: **Pico SDK**
- Upload Method: **UF2**
- CPU Speed: **150 MHz**
- PSRAM: **Disabled / 0**
- Debug Port: **Disabled / None**
- Knižnica: **Adafruit NeoPixel**

Postup:

1. Otvoriť súbor **RP2350-Coolant-Sensor.ino** v Arduino IDE.
2. Nainštalovať platformu Arduino-Pico a knižnicu Adafruit NeoPixel.
3. Nastaviť dosku a parametre podľa zoznamu vyššie.
4. Zostaviť projekt a nahrať firmvér cez UF2.
5. Otvoriť sériový monitor na 9600 baud a skontrolovať JSON riadky.

## Fan Control a AIDA64

Prepojenie s Fan Control zabezpečuje samostatný upravený plugin:

- **Plugin fork:** [MafiaRKD/Seeed-Studio-XIAO-SAMD21-Dual-Temperature-Sensor](https://github.com/MafiaRKD/Seeed-Studio-XIAO-SAMD21-Dual-Temperature-Sensor)
- **Pracovný Pull Request:** [Adapt Fan Control plugin for RP2350 Coolant and AIDA64](https://github.com/MafiaRKD/Seeed-Studio-XIAO-SAMD21-Dual-Temperature-Sensor/pull/1)

Plugin číta COM port určený premennou prostredia **SENSOR_COM_PORT**. V overenej zostave bolo použité **COM7**; na inom počítači alebo po zmene USB portu môže byť číslo COM odlišné.

Upravený plugin zapisuje teplotu aj do Windows Registry pre AIDA64 na ceste:

~~~text
HKCU\Software\FinalWire\AIDA64\ImportValues
~~~

AIDA64 používa hodnotu **DW1** ako celočíselnú teplotu v °C. Fan Control si pritom ponecháva desatinnú presnosť zo sériového JSON výstupu. Podrobnosti konfigurácie pluginu patria do jeho vlastného repozitára.

## Obmedzenia a poznámky

- Presnosť závisí od parametrov konkrétneho NTC termistora a tolerancie rezistora; firmvér používa nominálnu Beta charakteristiku 3950 K.
- Platný teplotný rozsah vo firmvéri je 0 až 100 °C.
- Za chybu sa považuje aj ADC priemer ≤ 2 alebo ≥ 4093.
- Firmvér nemení rýchlosť ventilátorov priamo; poskytuje iba teplotný údaj pre Fan Control.
- Automatická kalibrácia ani používateľský teplotný offset nie sú implementované.

## Licencia

Projekt je zverejnený pod licenciou **MIT**. Úplné znenie podmienok je v súbore [LICENSE](LICENSE).
