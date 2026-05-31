#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Oyun alanı boyutları
const int SATIR = 20;
const int SUTUN = 10;
const int KARE = 30; // kare boyutu

// 7 tane tetris þeklinin matris kılavuzu
int sekiller[7][4] = {
    1, 3, 5, 7, // I
    2, 4, 5, 7, // Z
    3, 5, 4, 6, // S
    3, 5, 4, 7, // T
    2, 3, 5, 7, // L
    3, 5, 7, 6, // J
    2, 3, 4, 5  // O
};

// Blokların koordinatlarını tutacak diziler
int blok[4][2];
int yedek[4][2];
int sonraki[4][2];

int tahta[SATIR][SUTUN] = {0};
int renk = 1;
int sonrakiRenk = 1;
int sekilTipi = 0;
int sonrakiTip = 0;

// Dosyadan skoru çekme
int enYuksekSkorAl() {
    ifstream dosya("highscore.txt");
    int s = 0;
    if (dosya >> s) return s;
    return 0;
}

// Dosyaya skoru kaydetme
void skoruKaydet(int s) {
    ofstream dosya("highscore.txt");
    dosya << s;
}

// Sınırları ve çarpmaları kontrol eden fonksiyon
bool carpismaVar() {
    for (int i = 0; i < 4; i++) {
        if (blok[i][0] < 0 || blok[i][0] >= SUTUN || blok[i][1] >= SATIR) return true;
        if (blok[i][1] >= 0 && tahta[blok[i][1]][blok[i][0]]) return true;
    }
    return false;
}

// Yeni parça üretme mantığı
void parcaOlustur() {
    sekilTipi = sonrakiTip;
    renk = sonrakiRenk;

    for (int i = 0; i < 4; i++) {
        blok[i][0] = sekiller[sekilTipi][i] % 2 + SUTUN / 2 - 1;
        blok[i][1] = sekiller[sekilTipi][i] / 2;
    }

    // Bir sonraki gelecek olanı seç
    sonrakiTip = rand() % 7;
    sonrakiRenk = 1 + rand() % 6;
    for (int i = 0; i < 4; i++) {
        sonraki[i][0] = sekiller[sonrakiTip][i] % 2;
        sonraki[i][1] = sekiller[sonrakiTip][i] / 2;
    }
}

int main() {
    srand(time(0));

    sf::RenderWindow window(sf::VideoMode(500, 600), "Tetris Projesi - Murat Can Sozer");
    window.setFramerateLimit(60);

    // Font yükleme
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Font yuklenemedi!" << endl;
    }

    int skor = 0;
    int silinenSatir = 0;
    int seviye = 1;
    int rekorSkor = enYuksekSkorAl();
    bool oyunBitti = false;

    float sayac = 0, hiz = 0.6f;
    sf::Clock saat;

    // ilk parçaları ata
    sonrakiTip = rand() % 7;
    sonrakiRenk = 1 + rand() % 6;
    parcaOlustur();

    while (window.isOpen()) {
        float dt = saat.getElapsedTime().asSeconds();
        saat.restart();
        if (!oyunBitti) sayac += dt;

        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed)
                window.close();

            if (!oyunBitti && ev.type == sf::Event::KeyPressed) {
                // Sola hareket
                if (ev.key.code == sf::Keyboard::Left) {
                    for (int i = 0; i < 4; i++) { yedek[i][0] = blok[i][0]; yedek[i][1] = blok[i][1]; blok[i][0] -= 1; }
                    if (carpismaVar()) for (int i = 0; i < 4; i++) { blok[i][0] = yedek[i][0]; blok[i][1] = yedek[i][1]; }
                }
                // Sağa hareket
                else if (ev.key.code == sf::Keyboard::Right) {
                    for (int i = 0; i < 4; i++) { yedek[i][0] = blok[i][0]; yedek[i][1] = blok[i][1]; blok[i][0] += 1; }
                    if (carpismaVar()) for (int i = 0; i < 4; i++) { blok[i][0] = yedek[i][0]; blok[i][1] = yedek[i][1]; }
                }
                // Döndürme kısmı
                else if (ev.key.code == sf::Keyboard::Up) {
                    if (sekilTipi == 6) continue; // Kare dönmez
                    int px = blok[1][0];
                    int py = blok[1][1];
                    for (int i = 0; i < 4; i++) {
                        int x = blok[i][1] - py;
                        int y = blok[i][0] - px;
                        blok[i][0] = px - x;
                        blok[i][1] = py + y;
                    }
                    if (carpismaVar()) for (int i = 0; i < 4; i++) { blok[i][0] = yedek[i][0]; blok[i][1] = yedek[i][1]; }
                }
                // Boşluk tuşu - Anında aşağı düşürme
                else if (ev.key.code == sf::Keyboard::Space) {
                    while (!carpismaVar()) {
                        for (int i = 0; i < 4; i++) { yedek[i][0] = blok[i][0]; yedek[i][1] = blok[i][1]; blok[i][1] += 1; }
                    }
                    for (int i = 0; i < 4; i++) { blok[i][0] = yedek[i][0]; blok[i][1] = yedek[i][1]; }
                    sayac = hiz;
                }
            }
        }

        // Aşağı ok tuşuyla hızlı düşürme
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) hiz = 0.05f;
        else hiz = 0.6f - (seviye * 0.05f);
        if (hiz < 0.05f) hiz = 0.05f;

        // Zaman akınca bloğu aşağıya kaydır
        if (sayac > hiz && !oyunBitti) {
            for (int i = 0; i < 4; i++) { yedek[i][0] = blok[i][0]; yedek[i][1] = blok[i][1]; blok[i][1] += 1; }

            if (carpismaVar()) {
                for (int i = 0; i < 4; i++) tahta[yedek[i][1]][yedek[i][0]] = renk;

                parcaOlustur();

                // Yukarıda yer kalmadıysa oyun biter
                if (carpismaVar()) {
                    oyunBitti = true;
                    if (skor > rekorSkor) {
                        rekorSkor = skor;
                        skoruKaydet(rekorSkor);
                    }
                }
            }
            sayac = 0;
        }

        // Satır dolduysa patlat ve temizle
        int kombo = 0;
        for (int i = SATIR - 1; i > 0; i--) {
            int say = 0;
            for (int j = 0; j < SUTUN; j++) {
                if (tahta[i][j]) say++;
            }
            if (say == SUTUN) {
                kombo++;
                silinenSatir++;
                for (int k = i; k > 0; k--) {
                    for (int j = 0; j < SUTUN; j++) tahta[k][j] = tahta[k - 1][j];
                }
                i++;
            }
        }

        // Klasik skor kuralları
        if (kombo == 1) skor += 100 * seviye;
        else if (kombo == 2) skor += 300 * seviye;
        else if (kombo == 3) skor += 500 * seviye;
        else if (kombo == 4) skor += 800 * seviye;

        // Seviye atlama (Her 10 satırda bir hızlanır)
        seviye = (silinenSatir / 10) + 1;

        // GHOST PIECE HESAPLAMA
        int hayalet[4][2];
        for (int i = 0; i < 4; i++) { hayalet[i][0] = blok[i][0]; hayalet[i][1] = blok[i][1]; }
        while (true) {
            bool duser = true;
            for (int i = 0; i < 4; i++) {
                if (hayalet[i][1] + 1 >= SATIR || (hayalet[i][1] + 1 >= 0 && tahta[hayalet[i][1] + 1][hayalet[i][0]])) {
                    duser = false;
                }
            }
            if (duser) {
                for (int i = 0; i < 4; i++) hayalet[i][1] += 1;
            } else {
                break;
            }
        }

        // EKRANA ÇİZME
        window.clear(sf::Color(30, 30, 30));

        // Oyun paneli arkalýðý
        sf::RectangleShape arka(sf::Vector2f(SUTUN * KARE, SATIR * KARE));
        arka.setPosition(20, 20);
        arka.setFillColor(sf::Color::Black);
        arka.setOutlineThickness(2);
        arka.setOutlineColor(sf::Color(120, 120, 120));
        window.draw(arka);

        // Kilitlenen eski blokları çiz
        sf::RectangleShape kareBlok(sf::Vector2f(KARE - 2, KARE - 2));
        for (int i = 0; i < SATIR; i++) {
            for (int j = 0; j < SUTUN; j++) {
                if (tahta[i][j] == 0) continue;
                kareBlok.setFillColor(sf::Color(70, 130, 180));
                kareBlok.setPosition(j * KARE + 20, i * KARE + 20);
                window.draw(kareBlok);
            }
        }

        // Hayalet parçayı saydam çizdirme
        kareBlok.setFillColor(sf::Color::Transparent);
        kareBlok.setOutlineThickness(1);
        kareBlok.setOutlineColor(sf::Color(255, 255, 255, 80));
        for (int i = 0; i < 4; i++) {
            if (hayalet[i][1] >= 0) {
                kareBlok.setPosition(hayalet[i][0] * KARE + 20, hayalet[i][1] * KARE + 20);
                window.draw(kareBlok);
            }
        }
        kareBlok.setOutlineThickness(0); // Çerçeveyi sıfırla

        // Aktif hareket eden kırmızı parça
        kareBlok.setFillColor(sf::Color(210, 60, 60));
        for (int i = 0; i < 4; i++) {
            if (blok[i][1] >= 0) {
                kareBlok.setPosition(blok[i][0] * KARE + 20, blok[i][1] * KARE + 20);
                window.draw(kareBlok);
            }
        }

        // Sağ paneldeki sonraki parça önizlemesi
        sf::Text ntxt("SIRADAKÝ", font, 16);
        ntxt.setPosition(360, 25);
        ntxt.setFillColor(sf::Color::Green);
        window.draw(ntxt);

        kareBlok.setFillColor(sf::Color(60, 190, 60));
        for (int i = 0; i < 4; i++) {
            kareBlok.setPosition(sonraki[i][0] * KARE + 360, sonraki[i][1] * KARE + 60);
            window.draw(kareBlok);
        }

        // Skor ve Arayüz Yazıları
        sf::Text t1("SKOR: " + to_string(skor), font, 18);
        t1.setPosition(350, 190);
        t1.setFillColor(sf::Color::White);
        window.draw(t1);

        sf::Text t2("SEVÝYE: " + to_string(seviye), font, 18);
        t2.setPosition(350, 240);
        t2.setFillColor(sf::Color::White);
        window.draw(t2);

        sf::Text t3("REKOR: " + to_string(rekorSkor), font, 16);
        t3.setPosition(350, 290);
        t3.setFillColor(sf::Color::Yellow);
        window.draw(t3);

        // Oyun biterse ekrana basılacak yazı
        if (oyunBitti) {
            sf::RectangleShape bittiArka(sf::Vector2f(500, 600));
            bittiArka.setFillColor(sf::Color(0, 0, 0, 220));
            window.draw(bittiArka);

            sf::Text bitisYazisi("OYUN BÝTTÝ", font, 35);
            bitisYazisi.setPosition(140, 260);
            bitisYazisi.setFillColor(sf::Color::Red);
            window.draw(bitisYazisi);
        }

        window.display();
    }

    return 0;
}
