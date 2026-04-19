# AquaSmart V1.0 – Intelligens Akvárium Vezérlő és Szimulációs Rendszer
## Készítette: Németh János – PVOSN6
## Dátum: 2026. április 19.
**Tinkercad projekt link:**  
https://www.tinkercad.com/things/aAEbDhE30gK-akvarium/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard


**1. Bevezetés és Személyes motiváció**  

Őszintén szólva, a dokumentáció írásának pillanatában egyetlen akvárium sincs a szobámban. Ugyanakkor régi álmom egy saját axolotl tartása. A megvalósítás útjában egyetlen, de annál nagyobb akadály áll: a családom (és jómagam is) pontosan tudja, hogy a rám bízott vízi élőlények hosszú távú túlélési esélyei hát finoman szólva is megkérdőjelezhetőek lennének.  

Mivel az akvarisztika alapból sem egy olcsó hobbi, teljesen jogos volt az itthoni vétó: felesleges pénzkidobás az egész, ha a rám bízott élőlények végül nem bírják sokáig a gondozásom alatt. Adta magát a mérnöki megoldás: automatizáljuk a feladatot! Amikor azonban elkezdtem kutatni a piacon kapható akváriumvezérlők után, hamar kiderült, hogy a komolyabb megoldásokat képviselő rendszerek (mint például Neptune Apex) ára kiegészítőkkel együtt simán karcolja a félmillió forintot. Ez egy otthoni, hobbi szintű akváriumnál teljesen irreális és vállalhatatlan költség.  

Mivel az egyetemi projekt keretében úgyis készítenem kellett egy mikrokontroller alapú rendszert, logikus lépésnek tűnt, hogy megpróbáljam saját magam megvalósítani az AquaSmart V1.0-t.  

A projekt célja egy olyan megfizethető, mikrokontroller-alapú okosrendszer tervezése és szoftveres szimulálása volt, ami ipari gyakorlatból ismert stabil szoftveres logikával képes átvenni a napi rutin (etetés, hőmérséklet- és vízszint-szabályozás, világítás) terhét a felhasználótól. Ha a megírt, stabil, fagyásmentes működésre tervezett kóddal be tudom bizonyítani, hogy egy saját fejlesztésű elektronika képes helyettem is életben tartani a jövőbeli lakókat – ráadásul a gyári rendszerek árának töredékéért –, talán itthon is zöld utat kaphat az axolotl-projekt.

**Főbb funkciók:**
-	***Okos klímaszabályozás (Kettős hiszterézissel):*** A rendszer folyamatosan méri a víz hőfokát. Nemcsak be/ki kapcsol, hanem egy hiszterézis sávot (pl. fűtés 15 °C alatt be, de csak 16,5 °C-nál ki) alkalmaz, így védi a reléket és a fűtőszálat a folyamatos "kattogástól".
-	***Vízszint-felügyelet:*** Úszókapcsoló segítségével figyeli a – szándékosan is előidézett – párolgást és kritikus szintnél automatikusan bekapcsolja az utántöltő vízpumpát.
-	***Fényérzékelő alapú világítás:*** A rendszer a szoba természetes fényviszonyaihoz (lux érték) igazítja az akvárium nappali világításának fényerejét, ezzel energiát takarítva meg. Alacsony fényintenzitás (előre beállított küszöbérték) alatt a világítás automatikusan kikapcsol, biztosítva a teljes sötétséget az éjszakai időszakban. Ez nemcsak energiahatékonysági szempontból előnyös, hanem támogatja az élőlények természetes nappali–éjszakai (cirkadián) életciklusát is.
-	***Elakadásmentes automata etető:*** Egy szervomotoros dob adagolja a tápot, melynek szoftveres vezérlése "Állapotgép" (State Machine) logikára épül, így etetés közben sem fagy le a rendszer többi funkciója.
-	***Folyamatos pH-felügyelet:*** A rendszer analóg bemeneten keresztül valós időben monitorozza az akváriumvizének kémhatását. A beérkező nyers adatokat a mikrokontroller egy szoftveres, lineáris közelítő képlet segítségével demonstrációs pH-értékké alakítja, amely folyamatosan nyomon követhető az LCD-kijelzőn, így azonnal észrevehető a halak számára veszélyes vízminőség-romlás.
-	***Információs LCD-kijelző:*** Egy 16x2-es kijelzőn, lapozható formában jelennek meg az élő adatok (Hőfok, pH, Vízszint, Fény%, Következő etetés ideje).  


**2. Felhasznált alkatrészek**

A Tinkercad környezet kiváló a szoftveres logika, a matematikai képletek és a folyamatvezérlés (Klíma, LCD frissítés) tesztelésére. Ugyanakkor az oktatási szoftver korlátozott az ipari szenzorok és az okosotthonos (IoT) chipek szimulációjában.

Éppen ezért a projekt tervezése során ketté lett választva a ***szimulált demonstrációs hardver*** és a ***valós, megépíthető hardver*** listája. A valós megvalósítás becsült anyagköltsége ~45 000–89 000 Ft között mozog, amely a piacon kapható hasonló tudású (pl. Neptune Apex [~500 000 Ft]) rendszerek árának töredéke.

**Szoftveres környezet:**  
A projekt kódja C++ nyelven készült az Arduino IDE irányelvei alapján. A hardver hiánya miatt a fizikai áramkör építése és a kód futtatása teljes egészében az Autodesk Tinkercad felhőalapú szimulátorában történt. 

**Alkalmazott Tinkercad komponensek:**  
- 1 db Arduino Uno R3,
- 1 db I2C LCD kijelző (16x2),
- 1 db mikro szervó,
- 1 db TMP36 analóg hőmérő,
- 1 db LDR fotoellenállás,
- 1 db potenciométer (pH szimuláció),
- 1 db tolókapcsoló (vízszint),
- valamint a reléket és hűtést/fűtést szimuláló színes LED-ek (Piros, kék, sárga, fehér).


![AquaSmart Áramkör](images/Kép1.png)  


**Hardveres összehasonlító táblázat:**

| Kategória |	Tinkercad Szimuláció	| Valós, Piaci Ajánlás	| Indoklás (Valós hardverhez) |
| :---: | :---: | :---:| :---: |
| **Mikrovezérlő** |	Arduino UNO	| ESP32 DevKit V1	| Hatalmas memória (SRAM), beépített Wi-Fi modul a telefonos applikációhoz, valós idejű operációs rendszer (FreeRTOS) támogatása. |
| **Hőmérséklet** |	TMP36 (Analóg)	| DS18B20 (Digitális)	| Gyárilag vízálló rozsdamentes acél tokozás. A digitális jel miatt nem zavarja meg a hosszú kábel miatti feszültségesés. |
| **pH Mérés** |	Potenciométer	| Ipari pH szonda	| Az olcsóbb szondák idővel fals adatok adhatnak. Az ipari verziók folyamatos víz alatti merítésre vannak tervezve. |
| **Időzítés** |	millis() alapú	| DS3231 RTC modul	| Valós idejű óra saját elemmel. Áramszünet esetén sem felejti el az időt, lehetővé teszi a másodpercre pontos, naptár alapú etetést. |
| **230V Vezérlés** |	Sima LED-ek	| 4 csat. Optocsatolós Relé |	Érintésvédelmi okokból kötelező! A mikrovezérlőt galvanikusan (fénnyel) választja el a 230 V-os fűtőszáltól és világítástól. |
| **Etető motor** |	Mikro szervó	| MG996R Szervó	| Fém fogaskerekes kivitel. Ha a haltáp megszorul a dobban, nem darálja le a műanyag fogaskerekeket. |
| **Tápellátás** |	5V USB	| LM2596 Step-Down	| A 12 V-os főtápból stabil 5 V-ot állít elő az ESP32-nek, megelőzve a feszültségingadozás miatti rendszerújraindulást. |  



**3. Szoftveres architektúra és stabilitás**

Egy folyamatosan, a nap 24 órájában üzemelő okosotthon vagy akváriumvezérlő rendszernél a legnagyobb kihívás nem a funkciók megírása, hanem a hosszú távú stabilitás elérése. Az AquaSmart V1.0 szoftveres gerincét ipari programozási minták alapján építettem fel.

**3.1. A fejlesztés kronológiája**  
A projekt felépítése modulárisan történt. 
- Első lépésként az alapkoncepció és az I2C LCD-kijelző bekötése/programozása valósultak meg.
- Ezt követte a szenzorok (hőmérő, fényérzékelő, kapcsoló) integrálása és kalibrálása.
- A harmadik fázisban az aktuátorok (szervó, relé-LED-ek) vezérlési logikája került leprogramozásra.
- Végül a teljes kód optimalizálása történt meg a `delay()` függvények elhagyásával és a memóriavédelem beépítésével.

**3.2. Aszinkron működés és Multitasking ( `millis()` alapokon )**  
A fejlesztés kezdeti szakaszában a teljes program működése a klasszikus `delay()` alapú időzítésre épült. Ez a megközelítés elsőre egyszerűnek és jól működőnek tűnt, azonban a szimuláció során hamar jelentkeztek a korlátai. A rendszer működése „szaggatottá” vált: a kijelző frissítése akadozott, a szimulációs időzítő nem valós időben haladt, és egy 15 másodpercesre tervezett etetési ciklus a blokkoló várakozások miatt akár 20 másodpercig is elhúzódott.  
A probléma oka, hogy a `delay()` függvény a mikrokontroller működését teljesen blokkolja a megadott időtartamra. Ezalatt a rendszer nem képes más feladatokat végrehajtani, így gyakorlatilag „megvakul” a külső eseményekre.  
Ennek kiküszöbölésére a projekt során teljesen elhagytam a blokkoló várakozásokat és áttértem a `millis()` függvényen alapuló időzítésre. A `millis()` a rendszer indulása óta eltelt időt méri, így lehetővé teszi, hogy a program folyamatosan fusson, miközben csak akkor hajt végre egy adott műveletet, ha a szükséges időköz ténylegesen eltelt.  
A fő programciklus (loop) így másodpercenként több ezerszer lefut, és minden egyes iterációban ellenőrzi az időzítési feltételeket. Ez a megközelítés időosztásos, nem blokkoló működést eredményez (cooperative multitasking jelleggel), amely lehetővé teszi a szenzorok folyamatos figyelését, a kijelző frissítését és az aktuátorok azonnali vezérlését, egymás működésének akadályozása nélkül.  
Ez a szemléletváltás jelentette a projekt egyik legfontosabb mérföldkövét, és alapvetően meghatározta a rendszer későbbi stabilitását.

**3.3. Állapotgép (State Machine) az automata etető vezérléséhez**  
Az automata etető működése egy időben elnyúló folyamat: a szervómotornak ki kell nyitnia, egy meghatározott ideig nyitva kell maradnia, majd vissza kell zárnia. Ezt a működést egy egyszerű állapotgéppel valósítottam meg.  
Amikor elérkezik az etetés ideje, a rendszer átvált „etetés folyamatban” állapotba, a szervómotor kinyit, és rögzítésre kerül a nyitás időbélyege (etetesKezdete). A program ezt követően nem várakozik, hanem a fő ciklus tovább fut, így a többi alrendszer (szenzorok, kijelző, szabályozás) zavartalanul működik. A következő ciklusok során a program minden iterációban ellenőrzi, hogy eltelt-e a beállított nyitvatartási idő. Amennyiben igen, a szervó visszatér az alaphelyzetbe és a rendszer kilép az etetés állapotából.  
Ez a megközelítés lehetővé teszi, hogy az etetési folyamat időzítetten, mégis nem blokkoló módon működjön, miközben a rendszer többi része folyamatosan aktív marad. Az állapotgép alkalmazása általánosan használható mintát biztosít minden olyan feladathoz, amely több lépésből áll és időben elnyúló végrehajtást igényel.

**3.4. SRAM Memóriavédelem**  
Az Arduino mindössze 2 Kilobájt (2048 bájt) dinamikus memóriával (SRAM) rendelkezik. A képernyőre kiírt szövegek (String változók) folyamatos módosítása dinamikus memóriafoglalással jár, ami idővel "kilyuggatja", töredezetté teszi a memóriát (Memory Fragmentation). Amikor az Arduino nem talál egybefüggő szabad helyet, túlírja a memóriát, ami a rendszer lefagyásához vagy újraindulásához vezet.  

***Megoldás:***  
A kódban a `setup()` részben a `String.reserve(20)` metódussal a program indulásakor fixen "lebetonoztam" a szükséges memóriablokkokat a változóknak. Így az adat frissítésekor a rendszer ugyanazt a biztonságos tárhelyet írja felül, megelőzve a memóriaszivárgást és csökkentve a memóriafragmentáció kockázatát, de azt teljes mértékben nem szünteti meg.

**3.5. Veszteségmentes szenzor-adatfeldolgozás**  
A projekt kezdetén az analóg szenzorok (pl. pH-szonda) értékének átalakítására a beépített `map()` függvényt használtam. Ennek azonban volt egy nagy hátránya: a `map()` kizárólag egész számokkal (integer) számol, a tizedesjegyeket automatikusan csonkolja. Ez azt eredményezte, hogy a 10 bites (0–1023) analóg-digitális konverter (ADC) maximális felbontásának az egész számokra korlátozott működése miatt kvantálási hibát és lépcsőzetes kimenetet eredményez. Az eredmény pedig "darabos", hirtelen ugráló lesz (pl. 7.1-ről 7.2-re ugrik).  
Ennek elkerülése érdekében dobtam a `map()` függvény használatát a kritikus szenzoroknál. Helyette explicit lebegőpontos (float) matematikai képletekkel próbálkoztam. Ezzel a módszerrel a mikrokontroller veszteségmentesen, a hardver maximális felbontásával dolgozza fel az analóg jeleket. Bár biológiai szempontból a századpontos pH-ingadozás nem mindig kritikus, sőt… a természetben a nap folyamán amúgy is folyton változik. Szoftveres szempontból ez a folytonos, sima adatsor elengedhetetlen feltétele egy jövőbeli PID (Proporcionális-Integráló-Deriváló) szabályozó algoritmus (pl. automata CO2 adagoló) stabil működésének, amely valószínűleg zavarba jönne a darabos adatugrásoktól.  

**4. A Rendszer Funkciói és Működési Logikája**  

Ebben a fejezetben a rendszer egyes alrendszereinek működését és a hozzájuk tartozó vezérlési logikát mutatom be. A hangsúly nemcsak a fizikai beavatkozásokon, hanem az azokat vezérlő szoftveres megoldásokon is van, különös tekintettel a stabil és villódzásmentes működésre, valamint a robusztus szabályozási technikákra.

**4.1. Információs Kijelző**
Mivel a projektben használt 16x2-es LCD kijelző karakterszáma korlátozott, az összes szenzoradat (hőfok, pH, lux, vízszint, etetés) nem jeleníthető meg egyszerre. Ezt a szoftver egy időzített, "lapozós" felhasználói felülettel (UI) oldja meg. A képernyő meghatározott időközönként vált a főképernyő (Klíma és Vízszint) és a másodlagos képernyő (pH, Etetés, Fényerő) között, így a felhasználó minden információt megkap anélkül, hogy a felület zsúfolttá válna.  
A lapozás és a folyamatos adatfrissítés komoly szoftveres kihívást is jelentett. Munkatársam felhívta a figyelmem arra, hogy a 1602-es I2C LCD kijelzők lassan reagálnak a teljes képernyőtörlésre (`lcd.clear()`), ami a program ismétlődő lefutásakor zavaró villódzást okoz. Ennek kiküszöbölésére egy egyedi `lcdWrite()` segédfüggvényt írtam: a rendszer eltárolja a kijelzőn lévő előző sorokat egy memória bufferben, és csak akkor küld új adatot a kijelzőnek, ha a mért érték (delta) ténylegesen megváltozott, ezzel csökkentve az I2C busz terhelését és növelve a rendszer válaszkészségét. Képernyőtörlés helyett az új szöveg végét a kód automatikusan feltölti "szóköz" (space) karakterekkel a 16. karakterig, így villódzás nélkül "letarolva" a régi adatokat.

**4.2. Kettős Hiszterézis a Klímaszabályozásban**
A TMP36 szenzor analóg feszültségértékét a kód Celsius-fokká alakítja. A fűtés (Piros LED/Relé) és hűtés (Kék LED/Ventilátor) vezérlése nem egyetlen határértékhez van kötve.
- ***Fűtés be:*** 15,0 °C alatt. ***Fűtés ki:*** 16,5 °C felett.
- ***Hűtés be:*** 20,0 °C felett. ***Hűtés ki:*** 18,5 °C alatt.

***Indoklás:***  
A 1.5 °C-os "holt tér" (hiszterézis sáv) megakadályozza, hogy a határértéken (pl. pont 15,0 °C-nál) a relé és a fűtőszál másodpercenként ki-be kapcsoljon, ami drasztikusan csökkentené a hardver élettartamát.  
A hűtési funkció tervezésénél fontos figyelembe venni a termodinamikai fizikai korlátokat. A prototípusban alkalmazott 12 V-os PC-ventilátor a vízfelszín fölött áramoltatva a levegőt párolgási hőelvonással hűti a vizet. Ennek a módszernek a hatásfoka azonban erősen függ a környezeti feltételektől (különösen a páratartalomtól), és jellemzően legfeljebb 2–4 °C hőmérsékletcsökkenést tesz lehetővé a szobahőmérséklethez képest.  
Ez egy nyári, akár 30–35 °C-os lakókörnyezetben nem elegendő hidegvízi élőlények (például a 16–20 °C-ot igénylő axolotl) tartásához.  
Az AquaSmart rendszer hardveres architektúrája azonban fel van készítve erre a korlátra. Egy beépített optocsatolós relé modul lehetővé teszi, hogy a mikrokontroller a ventilátoros hűtés helyett – minimális szoftveres módosítással – egy nagy teljesítményű, 230 V-os kompresszoros akváriumhűtőt (chiller) vezéreljen. Ezáltal a rendszer képes stabilan tartani a beállított célhőmérsékletet még szélsőséges környezeti feltételek mellett is.  
Fontos ugyanakkor megjegyezni, hogy klimatizált helyiségben (pl. 22–24 °C szobahőmérséklet mellett) a ventilátoros hűtés önmagában is elegendő lehet a kívánt vízhőmérséklet fenntartásához. Ez jelentős költségelőnyt jelent, mivel az akváriumhűtő berendezések ára általában nagyságrendekkel meghaladja az egyszerű ventilátoros megoldásokét.

**4.3. Nappali Világítás Energiaoptimalizálása**  
Az akvárium világításának vezérlése nem egy egyszerű ki/be kapcsoló logika alapján működik. Az LDR (fotoellenállás) által mért környezeti fényerő (lux) értékét a mikrokontroller a beépített `map()` függvénnyel egy 0–255 közötti PWM (impulzusszélesség-modulációs) jellé alakítja. A logika fordítottan arányos: minél sötétebb van a szobában, annál erősebben világít az akvárium nappali LED-je, kompenzálva a fényhiányt. Emellett beépítésre került egy alsó küszöbérték is: teljes sötétség (éjszaka) esetén a rendszer 0-ra veszi a PWM-jelet, azaz lekapcsolja a világítást, hogy támogassa az élőlények természetes cirkadián ritmusát és energiát takarítson meg.

**4.4. Biztonsági Vízszint Felügyelet és Automata Utántöltés**
Egy digitális bemenetre kötött (`INPUT_PULLUP`) úszókapcsoló figyeli a rendszer vízszintjét. Ennek a funkciónak kiemelkedő rendszerszintű jelentősége van: mivel az AquaSmart hűtési mechanizmusa ventilátoros, intenzív párologtatáson alapul. A vízszint a hűtés során szándékosan csökken. Az úszókapcsoló és az automata utántöltő vízpumpa ezt a kikényszerített párolgási veszteséget kompenzálják. Amikor a vízszint lecsökken, a szoftver azonnal beavatkozik és HIGH jelet küld a szivattyút vezérlő relének, az LCD-n pedig megjeleníti a "V:!!" vészjelzést. Ezzel az önműködő ciklussal a rendszer egyszerre tartja stabilan a hőmérsékletet és a vízmennyiséget, megvédve a szűrőket a szárazon futástól.


![AquaSmart](images/Kép2.png)  


**5. Tesztelés és a Szimuláció Eredményei**  

A fizikai megvalósítást megelőzően a teljes szoftveres logikát és a hardveres interakciókat az Autodesk Tinkercad környezetében teszteltem. A szimuláció során a valós fizikai behatásokat a szenzorok (potenciométerek, csúszkák) manuális állításával modelleztem.

**5.1. A tesztelés folyamata és megfigyelések:**  
- ***Klímaszabályozás tesztje:*** A TMP36 hőmérsékletszenzor csúszkájának mozgatásával vizsgáltam a határértékeket. A beépített hiszterézis (holt tér) hibátlanul működött: a fűtést szimuláló piros LED pontosan 15,0 °C-nál kapcsolt be, de a lekapcsolással megvárta a 16,5 °C-os értéket. A rendszer nem "rángatta" a kimenetet.
- ***Multitasking (Párhuzamos futás) ellenőrzése:*** A legkritikusabb teszt az automata etető működése közben zajlott. Amikor a szervómotor 90 fokos szögben állt (etetés), szándékosan átkapcsoltam a vízszintet szimuláló tolókapcsolót. Mivel a kód `millis()` alapú állapotgépet használ, a vízpumpa (sárga LED) az etetés közben is azonnal, késleltetés nélkül reagált.
- ***Kijelző stabilitása:*** Az LCD delta-frissítéses metódusának köszönhetően a képernyő a másodpercenkénti többszöri adatfrissítés ellenére is teljesen stabil maradt. A korábbi verziókban tapasztalt villódzás teljesen megszűnt, a karakterek nem ugráltak. A kódba épített `String.reserve()` memóriavédelem pedig drasztikusan csökkenti annak az esélyét, hogy egy jövőbeli fizikai megépítés során a 2 KB-os SRAM töredezettségéből (fragmentációjából) eredő fagyás lépjen fel.

**5.2. Teszteredmények összegzése**  
Összességében a Tinkercad-es szimuláció sikeresen igazolta a projekt kezdeti célkitűzéseit. A szoftver a mesterségesen előidézett extrém helyzetekben (hirtelen "rángatott" hőmérséklet-ugrások, szimulált párolgás és egyidejű folyamatok) is fagyásmentesen, stabilan üzemelt. A `millis()` alapú, blokkolásmentes architektúra és az állapotgépes vezérlés a gyakorlatban is bebizonyították, hogy egy egyszerű, költséghatékony mikrokontrollerből is kihozható egy ipari megbízhatóságú vezérlés. A tesztek alapján a rendszer logikája hibátlan, így fizikai megépítés esetén nyugodt szívvel rá lehetne bízni egy élő ökoszisztéma – akár egy kényes axolotl – napi felügyeletét is.


**6. Összegzés és Továbbfejlesztési Lehetőségek**

A projekt során egy komplex, ipari logikát (SRAM-memóriavédelem, állapotgépek, aszinkron időzítés) alkalmazó mikrokontrolleres rendszert sikerült tervezni, amely az okosotthonok és a modern akvarisztika elvárásainak is megfelel. A fejlesztés alatt a legnagyobb tanulság a dinamikus memóriakezelés veszélyeinek megismerése és a `delay()` függvény elhagyása volt, ami szintlépést jelentett a szoftver stabilitásában.
Bár a jelenlegi AquaSmart V1.0 kiváló alapot nyújt, egy esetleges fizikai megvalósítás (V2.0) során az alábbi hardveres és szoftveres továbbfejlesztések lennének indokoltak:

**6.1. Hardveres skálázhatóság:**  
- ***Átállás ESP32 mikrovezérlőre:*** Az Arduino Uno lecserélése egy ESP32-es chipre. A beépített Wi-Fi- és Bluetooth-modulok, valamint a többszörös memória- és számítási kapacitás megnyitná az utat az IoT (Internet of Things) integráció felé.
- ***Valós idejű óra (DS3231 RTC):*** A jelenlegi bekapcsolástól számított (`millis()`) időzítés helyett egy elemes RTC-modul garantálná, hogy az etetés napra és percre pontosan, akár áramszünet után is megfelelő időben történjen.
- ***Ipari szenzorok:*** A szimulált alkatrészek helyett folyamatos víz alatti üzemre tervezett pH-szonda és galvanikusan leválasztott, optocsatolós relék beépítése a 230 V-os hálózati biztonság érdekében.

**6.2. Szoftveres okosítások:**  
- ***NTP Időszinkronizáció:*** ESP32 használata esetén az internetről (Network Time Protocol) lekérdezett atompontos idő alkalmazása.
- ***Értesítések (Push Notifications):*** Egy okostelefonos applikáció (pl. Blynk vagy Home Assistant) bekötése, amely azonnal riasztást küld a felhasználó mobiljára, ha a vízszint kritikusan lecsökken, vagy a fűtés meghibásodik.
- ***PID Szabályozás:*** A sima ki/be kapcsolás (hiszterézis) helyett egy fejlett PID algoritmus integrálása a hőmérséklet még precízebb, tizedfokos tartásához.


**7. Függelék**

Arduino hardveres lábkiosztás:
- ***A0:*** pH Szonda (Potenciométer)
- ***A2:*** TMP36 Hőmérsékletszenzor
- ***A1:*** LDR Fényérzékelő
- ***D2:*** Úszókapcsoló (Vízszint - INPUT_PULLUP)
- ***D9:*** Szervómotor (PWM)
- ***D5, D6, D7, D8:*** Reléket szimuláló LED-ek (Fűtés, Hűtés, Pumpa, Világítás)
- ***A4 (SDA), A5 (SCL):*** I2C LCD Kijelző adatvonalai

