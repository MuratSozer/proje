Programlama II Dönem Projesi - Klasik Tetris Oyunu

Bu proje, Kocaeli Üniversitesi Yazılım Mühendisliği Bölümü YZM104 Programlama II dersinin dönem ödevi için geliştirilmiştir. Projede C++ dili ve SFML (Simple and Fast Multimedia Library) kütüphanesi kullanılmıştır.


 Murat Can Sözer
 250229076
 Tetris



Oyunda Neler Var?


**7 Farklı Blok ve Dönüş:** Oyunda klasik 7 adet tetris bloğu yer alıyor. Yukarı yön tuşuna basıldığında bloklar kendi merkezleri (pivot noktası) etrafında düzgünce dönüyor. Kare bloğu (O) orijinal oyundaki gibi dönmeyecek şekilde ayarlandı.

**Hayalet Parça (Ghost Piece):** Bloğun nereye düşeceğini önceden görebilmemiz için en alt kısımda şeffaf/çizgisel bir kılavuz parça sürekli güncelleniyor.

**Sıradaki Parça:** Ekranın sağ tarafındaki panelde, bir sonraki gelecek parça yeşil renkle önizleme olarak gösteriliyor.

**Skor ve Kombo Sistemi:** Dolaylı olarak silinen satır sayısına göre skor artıyor. Aynı anda birden fazla satır silindiğinde (kombo yapıldığında) alınan puan katlanıyor.

**Hızlanma ve Seviye:** Her 10 satır silindiğinde oyun seviye atlıyor ve blokların otomatik aşağı düşme hızı artıyor.

 **Yüksek Skor Kaydı:** Oyun bittiğinde eğer rekor kırıldıysa, skor bilgisayarda `highscore.txt` dosyasına kalıcı olarak yazılıyor. Oyun tekrar açıldığında bu dosyadan eski rekor okunup ekranda gösteriliyor.

Kontroller

- Sol / Sağ Ok Tuşları:** Bloğu sağa sola kaydırır.
- Yukarı Ok Tuşu:** Bloğu döndürür.
- Aşağı Ok Tuşu:** Bloğu daha hızlı aşağı indirir.
- Space (Boşluk):** Bloğu anında en alta düşürür.

