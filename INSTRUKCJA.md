# Mead 1.0.0 — instrukcja obsługi

Mead daje perkusji z samplera przestrzeń: wirtualne głośniki grają w wymodelowanym pokoju, a wirtualne mikrofony zbierają je z powrotem (wirtualny resampling, bez IR).

## Instalacja

1. Rozpakuj `release/Mead_1.0.0_MPC.zip` i skopiuj folder `Ml Dean - VST - Mead` do `VST2 Plugins` na dysku MPC.
2. MPC OS 3.10.1 lub nowszy. W Preferences → Enhancements włącz **Enable Enhancements** i **External Plugin Support**.
3. Zrestartuj MPC.
4. Dodaj Mead w slocie **Insert** programu perkusyjnego, z grupy **External Plugins**.

Przed testowaniem zapisz projekt.

## Droga sygnału

```
Perkusja → sampler (LoFi) → głośniki: dół / środek / góra + stopa → mikrofony bliskie, overheady, pokojowe + pokój → Level → Blend
```

## Strony na ekranie

Strony: MAIN, KICK, LOW, MID, HIGH, OH, MICS, ROOM, LOFI. Wszystkie są w jednym rzędzie przycisków, kolejne przewija się strzałką.

Na stronach KICK, LOW, MID, HIGH, OH i MICS jest przycisk **Solo**. Kilka solo naraz gra razem.

## MAIN
| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| Mode | Live / Standard / Mix | Standard | Gęstość obliczeń, patrz niżej |
| Room | Closet / Studio / Cellar / Hall | Hall | Pomieszczenie |
| Blend | 0 do 100 % | 70 % | Miks równoległy: 0 to czysty sygnał, 100 to sam Mead |
| Dry | -60 do 6 dB | -3 dB | Suchy sygnał po samplerze, wewnątrz Meada; −60 wyłącza |
| Closeness | -10 do 10 | 1 | Plus: więcej mikrofonów bliskich, minus: więcej pokojowych |
| Level | -18 do 18 dB | -1.5 dB | Głośność Meada (nie zmienia czystego sygnału z Blend) |

## KICK: osobny głośnik i mikrofon stopy

| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| Kick Mic | -60 do 6 dB | -7 dB | Poziom mikrofonu stopy; −60 wyłącza |
| Mic Type | Punch / Flat / Condenser | Condenser | Charakter mikrofonu |
| Beater | 0 do 10 | 7 | 0: w otworze (więcej dołu), 10: przy bijaku (więcej ataku) |
| Gate Sens | 0 do 10 | 3 | Czułość bramki, która otwiera tor na uderzenia w dole |
| Gate Time | 30 do 400 ms | 90 ms | Jak długo bramka wybrzmiewa |
| Kick Tune | -12 do 12 st | 12 st | Strojenie w półtonach |
| Kick Drive | 0 do 10 | 0 | Przester |
| Kick In Room | 0 do 10 | 1 | Ile głośnik stopy pobudza pokój |

## LOW, MID, HIGH: trzy głośniki

Kontrolki są takie same na trzech stronach (wartości domyślne ze strony LOW).

| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| Low Mic | -60 do 6 dB | -13 dB | Mikrofon bliski; −60 wyłącza |
| Low Tune | -12 do 12 st | -3 st | Strojenie głośnika w półtonach |
| Low Drive | 0 do 10 | 0 | Przester |
| Low Pan | -10 do 10 | 3 | Panorama mikrofonu bliskiego |
| Low To OH | 0 do 10 | 10 | Ile głośnik słychać w overheadach |
| Low To Room | 0 do 10 | 10 | Ile pobudza pokój |
| Low Split | 80 do 300 Hz | 160 Hz | Granica pasm dół / środek (strona LOW) |
| High Split | 1200 do 6000 Hz | 2500 Hz | Granica pasm środek / góra (strona HIGH) |

Domyślne: MID: Tune 3, Drive 0.5, Pan −3, To OH 7, To Room 3. HIGH: Tune 3, Drive 0, Pan 4.5, To OH 3, To Room 7.

## OH: overheady

| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| OH Level | -60 do 6 dB | -13 dB | Poziom; −60 wyłącza |
| OH Height | 1.2 do 3 m | 2.7 m | Wysokość nad zestawem |
| OH Spread | 0 do 10 | 7 | Rozstaw stereo |
| OH Bright | 4000 do 18000 Hz | 13000 Hz | Jasność |

## MICS: mikrofony pokojowe

| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| Mics Level | -60 do 6 dB | -3 dB | Poziom; −60 wyłącza |
| Distance | 1 do 6 m | 2.3 m | Odległość od zestawu |
| Mics Spread | 0 do 10 | 7 | Rozstaw stereo |
| Low Cut | 20 do 400 Hz | 130 Hz | Obcięcie dołu |
| Mics Comp | 0 do 10 | 3 | Kompresja |

## ROOM: pomieszczenie

| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| Room Size | 50 do 200 % | 130 % | Wielkość względem wybranego pokoju |
| Walls | -5 do 5 | -3 | Ściany: miękkie (minus) lub twarde (plus) |
| Decay | 30 do 250 % | 170 % | Długość pogłosu |
| Reverb | 0 do 10 | 3 | Poziom ogona pogłosu |
| Predelay | 0 do 80 ms | 7 ms | Dodatkowe opóźnienie pogłosu |

## LOFI: stary sampler

| Kontrolka | Zakres | Domyślnie | Co robi |
| --- | --- | --- | --- |
| Sample Rate | 8 do 44.1 kHz | 24 kHz | Próbkowanie; 44.1 = czyste |
| Bits | 8 do 16 | 12 | Rozdzielczość; 16 = czyste |
| Filter | 4000 do 20000 Hz | 17000 Hz | Filtr wyjściowy |

## Tryby i procesor

| Tryb | Odbicia od ścian | Obciążenie jednego rdzenia* | Do czego |
| --- | --- | --- | --- |
| Live | tylko pierwsze | ok. 5% | granie |
| Standard | 1. i 2. rzędu | ok. 7% | codzienna praca |
| Mix | do 3. rzędu, osobno dla każdego głośnika | ok. 26% | bounce / resampling |

\* sam silnik, zmierzony osobnym programem na MPC Live pierwszej generacji.

W gęstym projekcie tryb **Mix** może przeciążyć MPC. Pracuj w Standard, włącz Mix, zrób bounce ścieżki perkusji i wyłącz wtyczkę.

## Programy

**Banquet Hall** (ustawienia startowe), **Studio**, **Cellar**, **Closet**: te same ustawienia w innym pomieszczeniu.
