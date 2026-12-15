// Generates pl.html from index.html. Run: node docs/build-pl.js
// Every English string must be found, otherwise the script stops (so edits in index.html are not silently missed).
const fs = require("fs");
let h = fs.readFileSync(__dirname + "/index.html", "utf8");
const T = [
	['<html lang="en">', '<html lang="pl">'],
	["<title>SV06 Reforged — new firmware for the original Sovol SV06</title>", "<title>SV06 Reforged — nowy firmware do oryginalnego Sovol SV06</title>"],
	["Custom Marlin 2.1.2.9 firmware for the original Sovol SV06: a spool tracker, night mode, delayed start, a redesigned status screen, input shaping and linear advance.", "Własny firmware na Marlinie 2.1.2.9 do oryginalnego Sovol SV06: licznik szpul, tryb nocny, opóźniony start, nowy ekran statusu, input shaping i linear advance."],
	['<a class="lang" href="pl.html" hreflang="pl">PL</a>', '<a class="lang" href="index.html" hreflang="en">EN</a>'],
	["<h1>Your SV06, <span>reforged</span>.</h1>", "<h1>Twój SV06, <span>przekuty</span>.</h1>"],
	["<p>New firmware for the original Sovol SV06. It knows how much filament is left, prints quietly at night, starts when you tell it to, and shows what matters on the screen.</p>", "<p>Nowy firmware do oryginalnego Sovol SV06. Wie, ile filamentu zostało, w nocy drukuje cicho, startuje wtedy, kiedy mu każesz, i pokazuje na ekranie to, co ważne.</p>"],
	[">Download firmware</a>", ">Pobierz firmware</a>"],
	[">Spool page</a></div>", ">Strona szpul</a></div>"],
	["Marlin 2.1.2.9 · board V131 · flashes from the SD card", "Marlin 2.1.2.9 · płyta V131 · wgrywany z karty SD"],
	['alt="Status screen during a print: temperatures, time left, elapsed, progress"', 'alt="Ekran statusu podczas druku: temperatury, pozostały czas, upływ, postęp"'],
	["<u>spools</u></b><span>tracked in grams on the printer</span>", "<u>szpul</u></b><span>liczonych w gramach na drukarce</span>"],
	["<u>switch</u></b><span>for quiet overnight prints</span>", "<u>przełącznik</u></b><span>do cichych nocnych wydruków</span>"],
	["<u>h</u></b><span>furthest delayed start</span>", "<u>h</u></b><span>najdłuższy opóźniony start</span>"],
	["<u>limits raised</u></b><span>over Sovol's stock firmware</span>", "<u>podniesionych limitów</u></b><span>względem fabrycznego firmware'u</span>"],
	[">What's new<", ">Co nowego<"],
	["Everyday features, right on the knob", "Codzienne funkcje pod pokrętłem"],
	["<span class=\"eyebrow\">Spool tracker</span><h3>Knows what's left on the spool</h3><p>Grams left on up to 8 spools, counted from what the extruder actually pushed. The printer picks the spool from the file's material, asks only when several match, and warns you before a print that needs more than is left. Set spools up from the <a href=\"spools.html\">spool page</a> over USB, or with <code>M1100</code>.</p>", "<span class=\"eyebrow\">Licznik szpul</span><h3>Wie, ile zostało na szpuli</h3><p>Gramy na maksymalnie 8 szpulach, liczone z tego, co ekstruder faktycznie wypchnął. Drukarka wybiera szpulę po materiale z pliku, pyta tylko, gdy pasuje kilka, i ostrzega przed drukiem, który potrzebuje więcej, niż zostało. Szpule ustawisz na <a href=\"spools.html\">stronie szpul</a> przez USB albo komendą <code>M1100</code>.</p>"],
	['alt="Spool list with grams left"', 'alt="Lista szpul z pozostałymi gramami"'],
	["<span class=\"eyebrow\">Night mode</span><h3>Slow and quiet, whatever the file asks for</h3><p>One switch in the menu makes printing slow and quiet for overnight prints and mutes the beeper. A moon on the status screen shows it's on.</p>", "<span class=\"eyebrow\">Tryb nocny</span><h3>Wolno i cicho, niezależnie od pliku</h3><p>Jeden przełącznik w menu spowalnia i wycisza druk na noc oraz wyłącza brzęczyk. Księżyc na ekranie statusu pokazuje, że jest włączony.</p>"],
	['alt="Status screen with night mode on"', 'alt="Ekran statusu z włączonym trybem nocnym"'],
	["<span class=\"eyebrow\">Menus</span><h3>The things you use, at the top</h3><p>Print, Level Bed, Change Filament, Spools and Night Mode sit at the top of the main menu. During a print it shows Pause, Night Mode, Stop and Tune.</p>", "<span class=\"eyebrow\">Menu</span><h3>To, czego używasz, na górze</h3><p>Drukuj, Poziomowanie stołu, Zmiana filamentu, Szpule i Tryb nocny są na górze menu głównego. Podczas druku menu pokazuje Pauzę, Tryb nocny, Stop i Strojenie. Napisy na samej drukarce są po angielsku.</p>"],
	['alt="Main menu"', 'alt="Menu główne"'],
	['alt="Menu during a print"', 'alt="Menu podczas druku"'],
	[">And also<", ">A do tego<"],
	["Small things that add up", "Drobiazgi, które się sumują"],
	["<h3>Delayed start</h3><p>Pick a file, choose “Start later” (30 minutes to 24 hours) and the screen counts down. Then it heats and prints on its own.</p>", "<h3>Opóźniony start</h3><p>Wybierz plik, „Start later” (od 30 minut do 24 godzin), a ekran odlicza. Potem drukarka sama się nagrzewa i drukuje.</p>"],
	["<h3>Printed marks</h3><p>Files you printed to the end get a check mark, or a count, in the file list.</p>", "<h3>Znaczniki wydruków</h3><p>Pliki wydrukowane do końca dostają na liście ptaszka albo licznik.</p>"],
	["<h3>Redesigned status screen</h3><p>Large time left and elapsed, a progress bar with the percentage inside, heater icons that fill with the power they get.</p>", "<h3>Nowy ekran statusu</h3><p>Duży pozostały i upłynięty czas, pasek postępu z procentem w środku i ikony grzałek, które wypełniają się według mocy.</p>"],
	["<h3>Input shaping and linear advance</h3><p>Cleaner corners at speed.</p>", "<h3>Input shaping i linear advance</h3><p>Czystsze narożniki przy szybkim druku.</p>"],
	["<h3>Bed mesh always on</h3><p>Applied after every homing, with no extra start G-code.</p>", "<h3>Siatka stołu zawsze włączona</h3><p>Stosowana po każdym bazowaniu, bez dopisywania G-code'u startowego.</p>"],
	["<h3>Runout sensor support</h3><p>For Sovol's optional sensor. Off by default, so printers without one work as before.</p>", "<h3>Czujnik końca filamentu</h3><p>Dla opcjonalnego czujnika Sovola. Domyślnie wyłączony, więc drukarki bez niego działają jak dotąd.</p>"],
	["<h3>Keep warm</h3><p>After a print the bed stays hot and the nozzle waits at 150°C, so the next print starts sooner. Off again after 30 minutes.</p>", "<h3>Podtrzymanie grzania</h3><p>Po wydruku stół zostaje gorący, a dysza czeka w 150°C, więc kolejny wydruk startuje szybciej. Po 30 minutach grzanie się wyłącza.</p>"],
	["<h3>One file, straight to print</h3><p>With a single file on the card, Print from media opens it directly. Print now comes first.</p>", "<h3>Jeden plik, od razu do druku</h3><p>Gdy na karcie jest jeden plik, Print from media od razu go otwiera. Print now jest na pierwszym miejscu.</p>"],
	["<h3>Printing from the PC</h3><p>Ready for OctoPrint over USB, so a slicer like OrcaSlicer can upload and print without the SD card.</p>", "<h3>Druk z komputera</h3><p>Gotowy na OctoPrint przez USB, więc slicer taki jak OrcaSlicer wysyła i drukuje bez karty SD.</p>"],
	[">Safety check<", ">Kontrola bezpieczeństwa<"],
	["<h3>Every build is checked against stock</h3>", "<h3>Każda wersja sprawdzana względem fabrycznej</h3>"],
	["<li>No value is hotter, faster or stronger than in Sovol's stock firmware.</li><li>The watchdog is on.</li><li>The firmware fits the fast part of the GD32's flash (at most 233,472 bytes) and starts above the bootloader.</li>", "<li>Żadna wartość nie jest gorętsza, szybsza ani mocniejsza niż w fabrycznym firmwarze Sovola.</li><li>Watchdog jest włączony.</li><li>Firmware mieści się w szybkiej części pamięci GD32 (najwyżej 233 472 bajty) i zaczyna się nad bootloaderem.</li>"],
	["<small>The bootloader isn't touched, so you can always go back by flashing Sovol's file the same way.</small>", "<small>Bootloader zostaje nietknięty, więc zawsze wrócisz do fabrycznego pliku Sovola tą samą drogą.</small>"],
	[">Install<", ">Instalacja<"],
	["<h3>Five steps, one SD card</h3>", "<h3>Pięć kroków, jedna karta SD</h3>"],
	["<li>Write down your Z offset and check that Sovol's stock file flashes from your card (<a href=\"https://github.com/Wheatlay/sv06-reforged/blob/main/docs/FIRST_BOOT.md\">first boot</a>, section 0).</li>", "<li>Zapisz swój Z offset i sprawdź, czy fabryczny plik Sovola wgrywa się z twojej karty (<a href=\"https://github.com/Wheatlay/sv06-reforged/blob/main/docs/FIRST_BOOT.md\">pierwsze uruchomienie</a>, sekcja 0).</li>"],
	["<li>Download the <code>.bin</code> from <a href=\"https://github.com/Wheatlay/sv06-reforged/releases/latest\">Releases</a>.</li>", "<li>Pobierz plik <code>.bin</code> z <a href=\"https://github.com/Wheatlay/sv06-reforged/releases/latest\">Releases</a>.</li>"],
	["<li>Copy it to a FAT32 microSD card (16 GB or smaller) under a name the printer has never seen, insert, power on, wait about 30 seconds (<a href=\"https://github.com/Wheatlay/sv06-reforged/blob/main/docs/FLASHING.md\">flashing guide</a>).</li>", "<li>Skopiuj go na kartę microSD FAT32 (do 16 GB) pod nazwą, której drukarka jeszcze nie widziała, włóż, włącz i odczekaj ok. 30 sekund (<a href=\"https://github.com/Wheatlay/sv06-reforged/blob/main/docs/FLASHING.md\">instrukcja wgrywania</a>).</li>"],
	["<li>On an EEPROM alert choose Reset, then set your Z offset again and run Level Bed.</li>", "<li>Przy alercie EEPROM wybierz Reset, potem ustaw Z offset i uruchom poziomowanie stołu.</li>"],
	["<li>Go through the first boot checklist before the first print.</li>", "<li>Przed pierwszym drukiem przejdź listę z pierwszego uruchomienia.</li>"],
	["<small>Only for the original Sovol SV06 (board V131, 128×64 screen with a knob). Not for the SV06 Plus or SV06 ACE. Not affiliated with Sovol. You flash at your own risk and stay near the printer on the first prints.</small>", "<small>Tylko do oryginalnego Sovol SV06 (płyta V131, ekran 128×64 z pokrętłem). Nie do SV06 Plus ani SV06 ACE. Projekt niezwiązany z Sovolem. Wgrywasz na własne ryzyko i przy pierwszych wydrukach zostajesz przy drukarce.</small>"],
	[">Source on GitHub</a> · GPL-3.0, built on Marlin · by <a", ">Kod na GitHubie</a> · GPL-3.0, na bazie Marlina · autor: <a"],
];
for (const [en, pl] of T) {
	if (!h.includes(en)) { console.error("NOT FOUND: " + en.slice(0, 80)); process.exit(1); }
	h = h.split(en).join(pl);
}
fs.writeFileSync(__dirname + "/pl.html", h);
console.log("pl.html written, " + T.length + " replacements");
