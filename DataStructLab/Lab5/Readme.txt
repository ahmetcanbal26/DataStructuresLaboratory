
DATA STRUCTURES - LAB 5: THREADED BINARY SEARCH TREE (Threaded BST)
PROJE EKİBİ VE İŞ BÖLÜMÜ

Bu proje, aşağıdaki iki ekip üyesi tarafından %50 - %50 oranında,
eşit iş paylaşımı ve ortak çalışma ile geliştirilmiştir:

1. Ahmet Can Bal 152120241033	
2. Emirhan Peker 152120241100


GÖREV DAĞILIMI
--------------------------------------------------------------------
Ahmet Can Bal 
- Temel düğüm ve ağaç yapısının (BSTNode & ThreadedBST) kurgulanması
- Ekleme (add) fonksiyonunun ve thread/child bağlantı güncellemelerinin yazılması
- Arama (find) ve uç değer bulma (min, max) fonksiyonlarının implementasyonu
- Bellek yönetimi ve bellek sızıntısı (memory leak) kontrolleri

Emirhan Peker 
- Silme (remove) fonksiyonunun ve tüm durumların (0, 1 ve 2 çocuklu düğümler) yazılması
- Sıralı gezinme fonksiyonlarının (next ve previous) implementasyonu
- Mevcut test senaryolarının (main.cpp) çalıştırılması ve ek uç durum (edge-case) testlerinin yazılması
- Kod entegrasyonu, hata ayıklama (debugging) ve dokümantasyon


ORTAK ÇALIŞMA NOTUAlgoritma tasarımı, pointer ve link tipi (CHILD / THREAD) kontrolleri ile 
kodun son test aşamaları her iki ekip üyesi tarafından birlikte gözden 
geçirilmiş ve doğrulanmıştır.
