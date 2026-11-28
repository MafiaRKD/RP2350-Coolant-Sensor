# Zapojenie RP2350-One a NTC termistora

## Elektrické zapojenie

~~~text
                  Waveshare RP2350-One

3V3 o───────[ Barrow 10 kΩ NTC ]───────┬────o GP29 / ADC3
                                       │
                                   [ 10 kΩ ]
                                   pevný rezistor
                                       │
GND o──────────────────────────────────┴────o GND

Integrovaná RGB LED: GP16
~~~

NTC tvorí hornú vetvu deliča (medzi 3V3 a meracím bodom). Pevný rezistor 10 kΩ je dolná vetva (medzi meracím bodom a GND). Merací bod je pripojený na GP29, ktorý je ADC3.

## Zoznam spojov

| Pin RP2350-One | Pripojenie |
|---|---|
| 3V3 | Prvý vývod NTC |
| GP29 (ADC3) | Druhý vývod NTC a jeden koniec pevného rezistora 10 kΩ |
| GND | Druhý koniec pevného rezistora 10 kΩ |
| GP16 | Integrovaná WS2812 RGB LED na doske |

NTC termistor je nepolárny, preto jeho dva vývody možno zameniť. Dôležité je zachovať umiestnenie termistora a pevného rezistora v deličke podľa schémy.

## Prečo je zapojenie takéto

Pri NTC medzi 3V3 a GP29 a pevnom rezistore medzi GP29 a GND platí:

~~~text
Rntc = Rfixed * (4095.0 / ADC - 1.0)
~~~

Ak by sa NTC a pevný rezistor v deličke vymenili, vzorec by sa musel zmeniť.

## Kontrola pred zapnutím

1. Overiť, že pevný rezistor má približne 10 kΩ.
2. Skontrolovať, že GP29 nie je omylom pripojený priamo na 3V3 alebo GND.
3. Overiť spoločnú zem (GND) dosky a deliča.
4. Na merací delič nepoužívať 5 V; vstup RP2350 pracuje s 3V3 logikou.
