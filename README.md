# İLERİ MİKROİŞLEMCİLER - TEMİZ ARŞİV

TM4C123GH6PM (CCS) laboratuvar ödevleri ve SharpDevelop (C# WinForms) seri port arayüzü.

## Kural
- İlk ödev klasörlerinde yalnızca seçilmiş temiz kaynak dosyaları bulunur (`Library.h` / `main.c`).
- İki platformlu ödev klasörlerinde `CCS/` ve `SharpDevelop/` alt klasörleri yer alır (`od4-sharpdevelop-saat-uart` ve `od5-ADC` ortak SharpDevelop arayüzünü kullanır).

## Klasörler
- `od1-lcd`: LCD sürücüsü ve ekran gösterimi
- `od2-led`: GPIO LED ve buton kontrolü
- `od3-saat`: Timer0 1Hz dijital saat + LCD
- `od4-sharpdevelop-saat-uart`: UART0 (`9600`, `8N1`) senkronizasyonu ve SharpDevelop arayüzü (`CCS/`, `SharpDevelop/`)
- `od5-ADC`: Sıcaklık/ADC okuma ve UART aktarımı (`CCS/`, `SharpDevelop/`)
- `od6-full`: Genişletilmiş birleşik proje (`CCS/`, `SharpDevelop/`)

## Not
- Eski/orijinal/deneme kodları kaldırıldı; yalnızca seçilmiş temiz çalışan sürüm bırakıldı.
- Açıklamalar ayrıca kodların başındaki yorumlarda da bulunur.
