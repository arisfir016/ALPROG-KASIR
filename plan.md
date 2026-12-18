# PLAN.md: Sistem Kasir dan Manajemen Inventaris Minimarket Berbasis C++

Rencana implementasi coding untuk UAS Algoritma dan Pemrograman (S1 Informatika, Semester Ganjil 2026/2027), tugas kelompok enam orang. Sumber tunggal rencana ini adalah `Modul_Lengkap_UAS_Sistem_Kasir_dan_Inventaris_C++.pdf` (73 halaman). Bila ada pertentangan antara file ini dan modul, modul yang berlaku.

Dokumen modul hanya berisi perancangan. Tahap berikutnya adalah menulis source code C++ dan mengujinya. File ini memuat semua yang dibutuhkan untuk tahap itu.

---

## 1. Ringkasan proyek

| Aspek | Ketentuan |
|---|---|
| Judul (tidak boleh diubah) | Sistem Kasir dan Manajemen Inventaris Minimarket Berbasis C++ (Console Application) |
| Bahasa | C++ dengan g++ atau compiler setara |
| Tempat menjalankan | CMD atau Terminal Visual Studio Code |
| Pendekatan | Procedural programming, satu fitur satu function |
| Penyimpanan data | Variabel dan array di memori; kembali ke data awal saat program ditutup |
| Cakupan | 6 modul, 13 fitur utama, 20 function, 16 aturan bisnis, 42 skenario uji, 4 simulasi |
| Pengguna | Satu jenis: operator kasir (tanpa login, tanpa hak akses) |
| Pembayaran | Tunai saja |

Tujuan program: menampilkan produk, mengelola keranjang, menghitung total dan diskon, memproses pembayaran, mencetak struk, serta mengelola stok dan laporan penjualan.

## 2. Batasan teknis

Wajib dipakai: function, if-else, switch-case, for, while, do-while, nested loop, cin dan cout, tipe data dasar (`int`, `string`), array satu dimensi, variabel global. Pustaka standar yang diizinkan: `iostream`, `string`, dan `iomanip` (opsional, untuk `setw`).

Dilarang: class dan object (OOP), struct, vector, pointer, file I/O, rekursi, database, GUI atau website, login, pembayaran kartu atau e-wallet, library kompleks, dan fitur di luar 13 fitur utama (termasuk menambah produk baru).

Aturan gaya dari modul:

- Setiap keputusan pada logika memakai satu kondisi sederhana. Operator logika gabungan (`&&` dan `||`) sengaja tidak dipakai, jadi pemeriksaan bersyarat ganda ditulis sebagai if bersarang.
- Penanganan input huruf pada kolom angka tidak diwajibkan (asumsi A08).
- Setiap function pendek dan satu tugas, supaya pemiliknya bisa menjelaskannya saat presentasi.
- Seluruh nilai rupiah bertipe `int`.

### Lima belas karakteristik yang harus tampak pada kode

| No. | Karakteristik | Wujud di kode |
|---|---|---|
| 1 | Bahasa C++ | Seluruh program |
| 2 | Berjalan di CMD atau Terminal | Antarmuka teks |
| 3 | Procedural programming | 20 function dipanggil dari `main()` |
| 4 | Function memisahkan fitur | Satu fitur satu function |
| 5 | if-else dan switch-case | if-else untuk validasi dan diskon; switch-case untuk menu |
| 6 | for, while, do-while | do-while untuk menu; for untuk menelusuri array; while untuk input pembayaran |
| 7 | Nested loop | `tampilkanProduk()`: kategori di luar, produk di dalam |
| 8 | cin dan cout | Semua input dan output |
| 9 | Tipe data, variabel, operator | `int` untuk rupiah dan jumlah, `string` untuk kode dan nama |
| 10 | Penyimpanan sementara | Array dan variabel |
| 11 | Tanpa database | Data awal ditulis langsung di program |
| 12 | Tanpa GUI atau website | Teks |
| 13 | Tanpa OOP | Tidak ada class, object, inheritance |
| 14 | Tanpa framework atau library kompleks | Pustaka standar dasar |
| 15 | Source code sederhana | Function pendek, satu tugas |

## 3. Hal yang harus dikonfirmasi ke dosen sebelum coding

Lima konsep ini dipakai rancangan tetapi belum tentu sudah diajarkan. Hasil konfirmasi menentukan apakah alternatif dipakai.

| Konsep | Dipakai untuk | Alternatif bila belum diajarkan | Keputusan |
|---|---|---|---|
| Array satu dimensi | Data produk dan baris keranjang | Enam produk disimpan di variabel terpisah dan dipilih dengan switch-case (panjang dan sulit dikembangkan) | **Dikonfirmasi:** pakai array satu dimensi sesuai rancangan |
| Tipe `string` dan header `string` | Kode dan nama produk (P001, Aqua 600 ml) | Kode diganti angka 1 sampai 6, tetapi bentuk P001 pada soal tidak terpenuhi | **Dikonfirmasi:** pakai `string` dan header `string` |
| Variabel global | Array dan penghitung dipakai semua modul | Array dikirim sebagai parameter ke setiap function | **Dikonfirmasi:** pakai variabel global sesuai bagian 5.2 |
| Function dengan parameter dan nilai balik | `hitungSubtotal`, `hitungDiskon`, `hitungTotalBayar`, `cariIndexProduk` | Hitung langsung di function pemanggil (kode berulang) | **Dikonfirmasi:** pakai parameter dan nilai balik sesuai bagian 6 |
| `setw` dari `iomanip` | Merapikan kolom tabel | Tabulasi atau spasi manual | **Dikonfirmasi:** pakai `setw` dari `iomanip` |

Status konfirmasi: **sudah dikonfirmasi** (18 Desember 2026). Kelima konsep dipakai sesuai rancangan; semua alternatif tidak dipakai. Konvensi bagian 5 dan 6 tetap berlaku tanpa penyesuaian.

## 4. Asumsi perancangan yang mengikat

Seluruh bab modul mengikuti asumsi ini. Mengubah salah satunya berarti mengubah semua bab terkait.

| Kode | Asumsi |
|---|---|
| A01 | Menu punya pilihan 1 sampai 11 dan 0 untuk keluar |
| A02 | Rupiah di terminal ditulis tanpa titik ribuan (35000) |
| A03 | Pembayaran dibatalkan dengan memasukkan uang 0 atau negatif |
| A04 | Diskon memakai pembagian bilangan bulat; semua harga awal berkelipatan Rp500 sehingga potongan 5% dan 10% selalu bulat |
| A05 | Persentase diskon ditentukan di `hitungDiskon()`; untuk tampilan "Diskon (10%)", `prosesPembayaran()` menurunkannya dari `diskon * 100 / totalBelanja` (variabel lokal `persenDiskon`) |
| A06 | Kapasitas array produk dan keranjang masing-masing 20 |
| A07 | Satu pelanggan dalam satu waktu, satu keranjang aktif |
| A08 | Pengguna selalu mengetik angka pada kolom angka |
| A09 | Mengubah jumlah menjadi 0 atau kurang ditolak; untuk membuang barang pakai menu Hapus |
| A10 | Kode produk peka huruf besar dan kecil; `p001` dianggap tidak terdaftar |
| A11 | Bila validasi gagal: tampilkan pesan dan kembali ke menu. Pengecualian hanya pembayaran, yang meminta uang berulang sampai cukup atau dibatalkan |
| A12 | Memasukkan barang ke keranjang tidak memesan stok; stok berkurang setelah pembayaran berhasil |
| A13 | Menu 10 memanggil `tampilkanStokMenipis()`; menu 11 memanggil `tampilkanRingkasanStok()` |
| A14 | Ringkasan persediaan menampilkan empat nilai: jumlah jenis produk, total unit stok, nilai persediaan, jumlah produk menipis |
| A15 | Belum ada transaksi berhasil: laporan menampilkan pesan khusus |
| A16 | `BATAS_MENIPIS = 5`; stok sama dengan atau kurang dari 5 dianggap menipis |

## 5. Data dan struktur program

### 5.1 Konstanta

| Nama | Nilai |
|---|---|
| `MAKS_PRODUK` | 20 |
| `MAKS_KERANJANG` | 20 |
| `JUMLAH_KATEGORI` | 3 |
| `BATAS_MENIPIS` | 5 |

### 5.2 Variabel global

| Variabel | Tipe | Fungsi |
|---|---|---|
| `kodeProduk[]` | string (array) | Kode unik, contoh P001 |
| `namaProduk[]` | string (array) | Nama produk |
| `kategoriProduk[]` | string (array) | Kategori produk |
| `hargaProduk[]` | int (array) | Harga satuan |
| `stokProduk[]` | int (array) | Persediaan |
| `jumlahProduk` | int | Banyak produk terisi (6) |
| `daftarKategori[]` | string (array) | Makanan, Sembako, Minuman (urutan ini) |
| `jumlahKategori` | int | 3 |
| `indexKeranjang[]` | int (array) | Posisi produk di array produk untuk tiap baris keranjang |
| `jumlahKeranjang[]` | int (array) | Jumlah beli tiap baris |
| `jumlahItemKeranjang` | int | Banyak baris keranjang terisi |
| `jumlahTransaksi` | int | Transaksi berhasil |
| `totalBarangTerjual` | int | Unit terjual |
| `totalOmzet` | int | Penjualan sebelum diskon |
| `totalDiskon` | int | Seluruh potongan |
| `totalPendapatan` | int | `totalOmzet - totalDiskon` |

Variabel lokal yang dipakai di function: `pilihan`, `kode`, `jumlah`, `jumlahLama`, `idx`, `posisi`, `i`, `j`, `totalBelanja`, `diskon`, `persenDiskon`, `totalBayar`, `uangPembayaran`, `kembalian`.

### 5.3 Data produk awal (array paralel, index sama berarti produk sama)

| Index | Kode | Nama | Kategori | Harga | Stok |
|---|---|---|---|---|---|
| 0 | P001 | Indomie | Makanan | 3500 | 30 |
| 1 | P002 | Beras 5 Kg | Sembako | 75000 | 10 |
| 2 | P003 | Aqua 600 ml | Minuman | 4000 | 25 |
| 3 | P004 | Teh Botol | Minuman | 5000 | 4 |
| 4 | P005 | Roti | Makanan | 8000 | 15 |
| 5 | P006 | Gula 1 Kg | Sembako | 17000 | 8 |

Nilai awal: `jumlahItemKeranjang = 0`, semua variabel laporan = 0. Total unit stok awal 92; nilai persediaan awal Rp1.231.000.

### 5.4 Keranjang

Keranjang tidak menyalin data produk. Ia hanya menyimpan index produk dan jumlah beli; nama dan harga selalu dibaca dari array produk. Baris ke-`k` keranjang adalah produk `indexKeranjang[k]` dengan jumlah `jumlahKeranjang[k]`.

Contoh keranjang Indomie 2, Aqua 1, Roti 3: `indexKeranjang = {0, 2, 4}`, `jumlahKeranjang = {2, 1, 3}`, `jumlahItemKeranjang = 3`.

### 5.5 Kerangka file

Usulan (bukan ketentuan modul): satu file `kasir.cpp` dengan urutan berikut, supaya kode enam orang bisa digabung tanpa konflik.

1. `#include`, `using namespace std;`
2. Konstanta dan variabel global beserta data awal
3. Prototype 20 function (daftar pada bagian 6)
4. `main()`
5. Function per modul, diberi komentar pembatas `// ===== MODUL n =====`

Perintah kompilasi usulan: `g++ kasir.cpp -o kasir -Wall -Wextra`. Modul mensyaratkan program terkompilasi tanpa peringatan.

## 6. Daftar 20 function

Nama dan parameter harus persis seperti tabel ini. Tanda tangan C++ pada kolom kedua adalah turunan dari tabel parameter dan nilai balik di modul.

| No. | Modul | Function | Tanda tangan | Memanggil |
|---|---|---|---|---|
| 1 | 1 | `main()` | `int main()` | `tampilkanMenuUtama()` dan 10 function menu |
| 2 | 1 | `tampilkanMenuUtama()` | `void tampilkanMenuUtama()` | - |
| 3 | 2 | `tampilkanProduk()` | `void tampilkanProduk()` | - |
| 4 | 2 | `cariProduk()` | `void cariProduk()` | `cariIndexProduk()` |
| 5 | 2 | `tampilkanStokMenipis()` | `void tampilkanStokMenipis()` | - |
| 6 | 2 | `cariIndexProduk()` | `int cariIndexProduk(string kode)` | - |
| 7 | 3 | `tambahKeKeranjang()` | `void tambahKeKeranjang()` | `cariIndexProduk()` |
| 8 | 3 | `lihatKeranjang()` | `void lihatKeranjang()` | `hitungSubtotal()`, `hitungTotal()` |
| 9 | 3 | `ubahJumlahBarang()` | `void ubahJumlahBarang()` | `cariIndexProduk()` |
| 10 | 3 | `hapusBarang()` | `void hapusBarang()` | `cariIndexProduk()`, `lihatKeranjang()` |
| 11 | 4 | `hitungSubtotal()` | `int hitungSubtotal(int harga, int jumlah)` | - |
| 12 | 4 | `hitungTotal()` | `int hitungTotal()` | `hitungSubtotal()` |
| 13 | 4 | `hitungDiskon()` | `int hitungDiskon(int totalBelanja)` | - |
| 14 | 4 | `hitungTotalBayar()` | `int hitungTotalBayar(int totalBelanja, int diskon)` | - |
| 15 | 5 | `prosesPembayaran()` | `void prosesPembayaran()` | `hitungTotal()`, `hitungDiskon()`, `hitungTotalBayar()`, `cetakStruk()`, `kosongkanKeranjang()` |
| 16 | 5 | `cetakStruk()` | `void cetakStruk(int totalBelanja, int diskon, int totalBayar, int uangPembayaran, int kembalian)` | `hitungSubtotal()` |
| 17 | 5 | `kosongkanKeranjang()` | `void kosongkanKeranjang()` | - |
| 18 | 6 | `tambahStok()` | `void tambahStok()` | `cariIndexProduk()` |
| 19 | 6 | `laporanPenjualan()` | `void laporanPenjualan()` | - |
| 20 | 6 | `tampilkanRingkasanStok()` | `void tampilkanRingkasanStok()` | - |

Function mandiri (tidak memanggil function lain, bisa dikerjakan dan diuji lebih dulu): `tampilkanProduk`, `tampilkanStokMenipis`, `cariIndexProduk`, `hitungSubtotal`, `hitungDiskon`, `hitungTotalBayar`, `kosongkanKeranjang`, `laporanPenjualan`, `tampilkanRingkasanStok`, `tampilkanMenuUtama`.

### 6.1 Perilaku tiap function

**Modul 1 (Anggota 1)**

- `main()`: isi data awal (cukup saat deklarasi global), lalu do-while: `tampilkanMenuUtama()`, baca `pilihan`, switch-case ke function yang sesuai, ulangi selama `pilihan != 0`. Setelah pilihan 0 cetak "Terima kasih. Program selesai." dan `return 0`. Bagian `default` mencetak "Pilihan tidak valid!" dan menu tampil lagi.
- `tampilkanMenuUtama()`: cetak 11 menu dan opsi keluar, lalu prompt `Pilihan Anda: `.

**Modul 2 (Anggota 2)**

- `tampilkanProduk()`: nested loop. Luar `i` per kategori (0 sampai 2), dalam `j` per produk; cetak produk hanya bila `kategoriProduk[j] == daftarKategori[i]`. Total 3 x 6 = 18 pemeriksaan, enam produk tercetak.
- `cariIndexProduk(kode)`: telusuri `kodeProduk`; bila sama kembalikan `i`, bila tidak ada kembalikan -1 (index valid mulai dari 0, jadi -1 aman sebagai tanda tidak ditemukan).
- `cariProduk()`: baca kode, panggil `cariIndexProduk`, tampilkan detail (kode, nama, kategori, harga, stok) atau "Kode produk tidak ditemukan!".
- `tampilkanStokMenipis()`: telusuri produk; yang stoknya `<= BATAS_MENIPIS` dicetak sebagai peringatan dan dihitung; bila tidak ada cetak "Semua stok aman.".

**Modul 3 (Anggota 3)**

- `tambahKeKeranjang()`: urutan validasi (BR02, BR03, BR04, BR05):
  1. Baca kode; `idx = cariIndexProduk(kode)`; bila -1 tolak.
  2. Baca jumlah; bila `<= 0` tolak.
  3. Telusuri keranjang untuk mencari baris produk ini (`posisi`) dan ambil `jumlahLama` (0 bila belum ada).
  4. Bila `jumlahLama + jumlah > stokProduk[idx]` tolak dengan pesan stok.
  5. Bila baris sudah ada, perbarui jumlahnya; bila belum, tambah baris baru dan `jumlahItemKeranjang++`.
  6. Cetak "Barang berhasil dimasukkan ke keranjang.". Keranjang berubah hanya bila sampai langkah 5.
- `lihatKeranjang()`: bila kosong cetak "Keranjang masih kosong."; bila tidak, cetak tiap baris (No, Nama Produk, Harga, Jumlah, Subtotal) dan "Total Belanja".
- `ubahJumlahBarang()`: urutan validasi (BR07): keranjang tidak kosong, kode terdaftar, barang ada di keranjang, jumlah baru `> 0`, jumlah baru `<= stok`. Bila lolos, jumlah pada baris diganti (bukan ditambah) dan cetak "Jumlah barang berhasil diubah.".
- `hapusBarang()`: validasi (BR08): keranjang tidak kosong, kode terdaftar, barang ada di keranjang. Geser semua baris sesudahnya satu langkah ke kiri dengan for, kurangi `jumlahItemKeranjang`, cetak "Barang berhasil dihapus dari keranjang.", lalu panggil `lihatKeranjang()`.

**Modul 4 (Anggota 4)**

- `hitungSubtotal(harga, jumlah)`: `harga * jumlah`.
- `hitungTotal()`: jumlahkan subtotal semua baris keranjang.
- `hitungDiskon(totalBelanja)`: periksa dari tingkat tertinggi: `>= 200000` maka 10%; `>= 100000` maka 5%; selain itu 0%. Potongan = `totalBelanja * persen / 100`. Urutan dari atas wajib: bila 100.000 diperiksa lebih dulu, total 250.000 salah mendapat 5%.
- `hitungTotalBayar(totalBelanja, diskon)`: `totalBelanja - diskon`.

**Modul 5 (Anggota 5)**

- `prosesPembayaran()`: lihat bagian 8.
- `cetakStruk(...)`: cetak judul, satu baris per barang (nama, jumlah, subtotal dari `hitungSubtotal`), rincian nilai, ucapan terima kasih. Harus dipanggil selagi keranjang masih berisi.
- `kosongkanKeranjang()`: `jumlahItemKeranjang = 0`.

**Modul 6 (Anggota 6)**

- `tambahStok()`: baca kode dan jumlah; validasi kode terdaftar dan jumlah `> 0`; `stok = stok + jumlah`; cetak "Stok <nama> sekarang: <stok baru>".
- `laporanPenjualan()`: bila `jumlahTransaksi == 0` cetak "Belum ada transaksi berhasil."; bila tidak, cetak lima nilai laporan. Function ini hanya membaca variabel laporan.
- `tampilkanRingkasanStok()`: telusuri produk untuk menjumlahkan stok, menjumlahkan `hargaProduk * stokProduk`, dan menghitung produk menipis; cetak empat nilai (A14).

## 7. Menu utama dan pemetaan

| Pilihan | Function | Modul |
|---|---|---|
| 1 | `tampilkanProduk()` | 2 |
| 2 | `cariProduk()` | 2 |
| 3 | `tambahKeKeranjang()` | 3 |
| 4 | `lihatKeranjang()` | 3 |
| 5 | `ubahJumlahBarang()` | 3 |
| 6 | `hapusBarang()` | 3 |
| 7 | `prosesPembayaran()` | 4 dan 5 |
| 8 | `tambahStok()` | 6 |
| 9 | `laporanPenjualan()` | 6 |
| 10 | `tampilkanStokMenipis()` | 2 |
| 11 | `tampilkanRingkasanStok()` | 6 |
| 0 | Pesan penutup, keluar dari perulangan | 1 |
| lainnya | "Pilihan tidak valid!" (`default`) | 1 |

Do-while dipilih karena menu harus tampil minimal sekali sebelum pengguna memilih, dan syarat `pilihan != 0` diperiksa di akhir.

## 8. Alur pembayaran (`prosesPembayaran()`)

1. Bila `jumlahItemKeranjang == 0`: cetak "Keranjang kosong, transaksi tidak dapat diproses!" dan berhenti.
2. Hitung `totalBelanja = hitungTotal()`, `diskon = hitungDiskon(totalBelanja)`, `totalBayar = hitungTotalBayar(totalBelanja, diskon)`; turunkan `persenDiskon = diskon * 100 / totalBelanja`; tampilkan ringkasan pembayaran.
3. Baca `uangPembayaran` (prompt: `Masukkan uang pembayaran (0 = batal): `). Bila `<= 0`: cetak "Pembayaran dibatalkan. Stok dan laporan tidak berubah." dan berhenti. Keranjang tetap berisi.
4. Bila uang kurang dari `totalBayar`: cetak "Uang kurang Rp n. Silakan masukkan ulang." (n = kekurangan) dan kembali ke langkah 3.
5. Bila uang cukup: `kembalian = uangPembayaran - totalBayar`. Pembayaran sah.
6. Kurangi stok tiap produk di keranjang sebesar jumlah belinya.
7. Perbarui laporan: `jumlahTransaksi++`, `totalBarangTerjual += jumlah semua baris`, `totalOmzet += totalBelanja`, `totalDiskon += diskon`, `totalPendapatan = totalOmzet - totalDiskon`.
8. Panggil `cetakStruk(...)` selagi keranjang masih ada.
9. Panggil `kosongkanKeranjang()`, lalu cetak "Transaksi berhasil.".

Stok (langkah 6) dan laporan (langkah 7) hanya berubah setelah pembayaran sah. Transaksi kurang, batal, atau keranjang kosong berhenti sebelum langkah 6.

Catatan implementasi (usulan): pada modul, perulangan pembayaran dijelaskan sebagai "selama uang lebih dari 0 dan kurang dari total bayar". Karena `&&` tidak dipakai, tulis sebagai `while (uangPembayaran > 0)` dengan if bersarang di dalamnya: bila uang cukup, proses transaksi lalu keluar dari perulangan; bila kurang, cetak kekurangan dan baca ulang.

### Perubahan data menurut peristiwa

| Peristiwa | Stok produk | Keranjang | Laporan |
|---|---|---|---|
| Barang dimasukkan ke keranjang | Tidak berubah | Bertambah atau diperbarui | Tidak berubah |
| Jumlah diubah atau barang dihapus | Tidak berubah | Diperbarui | Tidak berubah |
| Pembayaran kurang (diminta ulang) | Tidak berubah | Tidak berubah | Tidak berubah |
| Pembayaran dibatalkan | Tidak berubah | Tidak berubah (tetap berisi) | Tidak berubah |
| Pembayaran berhasil | Berkurang sebesar jumlah beli | Dikosongkan setelah struk | Bertambah satu transaksi |
| Stok ditambah (menu 8) | Bertambah | Tidak berubah | Tidak berubah |
| Program ditutup | Kembali ke data awal | Hilang | Kembali ke 0 |

Karena stok hanya berkurang oleh pembayaran (yang juga mengosongkan keranjang) dan peristiwa lain hanya menambah stok, jumlah di keranjang selalu kurang dari atau sama dengan stok.

## 9. Aturan bisnis

| Kode | Aturan | Inti |
|---|---|---|
| BR01 | Keunikan kode produk | Kode ditetapkan di data awal, tidak diubah program |
| BR02 | Validasi kode produk | `cariIndexProduk(kode) != -1` sebelum proses lain (pencarian, keranjang, tambah stok) |
| BR03 | Validasi jumlah | Jumlah harus `> 0`, diperiksa setelah kode valid |
| BR04 | Validasi stok | Jumlah lama di keranjang + jumlah baru `<=` stok |
| BR05 | Satu baris per produk | Produk yang sudah ada di keranjang memperbarui barisnya |
| BR06 | Keranjang kosong | Berlaku untuk ubah, hapus, bayar; lihat keranjang menampilkan pesan kosong |
| BR07 | Ubah jumlah | Urutan: kode, ada di keranjang, jumlah, stok |
| BR08 | Hapus barang | Geser baris ke kiri, kurangi `jumlahItemKeranjang` |
| BR09 | Diskon | `< 100000`: 0%; `100000` sampai `199999`: 5%; `>= 200000`: 10%; periksa dari tertinggi |
| BR10 | Validasi pembayaran | Uang kurang: ulang input; uang `<= 0`: batal |
| BR11 | Pengurangan stok | Hanya setelah pembayaran sah, tepat satu kali |
| BR12 | Penambahan stok | Kode terdaftar dan jumlah `> 0`; stok bertambah |
| BR13 | Pencatatan transaksi | Setelah pembayaran sah, sebelum keranjang dikosongkan |
| BR14 | Laporan | Total pendapatan = total omzet dikurangi total diskon |
| BR15 | Stok menipis | Stok `<= 5` diperingatkan dan dihitung; stok 6 ke atas tidak |
| BR16 | Katalog | Dikelompokkan per kategori: Makanan, Sembako, Minuman |

Prinsip umum: validasi dilakukan sebelum data berubah, stok dan laporan hanya berubah setelah pembayaran sah, dan perhitungan uang memakai bilangan bulat.

## 10. Pesan terminal dan format keluaran

Teks pesan di bawah harus identik di seluruh kode dan skenario uji. Lebar spasi kolom pada tabel boleh disesuaikan (dengan `setw` atau spasi), asalkan teks dan angkanya sama.

### 10.1 Pesan

| Kondisi | Pesan |
|---|---|
| Kode tidak terdaftar | `Kode produk tidak terdaftar!` |
| Kode tidak ditemukan (pencarian) | `Kode produk tidak ditemukan!` |
| Jumlah nol atau negatif | `Jumlah harus lebih dari 0!` |
| Jumlah melebihi stok | `Jumlah melebihi stok! Stok tersedia: n, sudah di keranjang: m` |
| Keranjang kosong | `Keranjang masih kosong.` |
| Keranjang kosong saat bayar | `Keranjang kosong, transaksi tidak dapat diproses!` |
| Barang tidak ada di keranjang | `Barang tidak ada di keranjang!` |
| Uang kurang | `Uang kurang Rp n. Silakan masukkan ulang.` |
| Pembayaran dibatalkan | `Pembayaran dibatalkan. Stok dan laporan tidak berubah.` |
| Belum ada transaksi | `Belum ada transaksi berhasil.` |
| Pilihan menu tidak valid | `Pilihan tidak valid!` |
| Berhasil masuk keranjang | `Barang berhasil dimasukkan ke keranjang.` |
| Berhasil ubah jumlah | `Jumlah barang berhasil diubah.` |
| Berhasil hapus | `Barang berhasil dihapus dari keranjang.` |
| Transaksi sukses | `Transaksi berhasil.` |
| Tambah stok sukses | `Stok <nama> sekarang: <stok baru>` |
| Stok aman | `Semua stok aman.` |
| Penutup program | `Terima kasih. Program selesai.` |

### 10.2 Prompt

```
Pilihan Anda: 
Masukkan kode produk : 
Masukkan jumlah pembelian: 
Masukkan jumlah baru : 
Masukkan jumlah stok tambahan: 
Masukkan uang pembayaran (0 = batal): 
```

### 10.3 Menu utama

```
==============================================
   MINIMARKET - KASIR DAN INVENTARIS
==============================================
 1. Tampilkan Daftar Produk
 2. Cari Produk
 3. Tambah Barang ke Keranjang
 4. Lihat Keranjang
 5. Ubah Jumlah Barang
 6. Hapus Barang dari Keranjang
 7. Pembayaran dan Cetak Struk
 8. Tambah Stok Barang
 9. Laporan Penjualan
10. Peringatan Stok Menipis
11. Ringkasan Persediaan Stok
 0. Keluar
==============================================
```

### 10.4 Katalog (menu 1)

```
============== DAFTAR PRODUK ==============
Kategori: Makanan
Kode Nama Produk       Harga Stok
P001 Indomie            3500    30
P005 Roti               8000    15

Kategori: Sembako
Kode Nama Produk            Harga   Stok
P002 Beras 5 Kg             75000     10
P006 Gula 1 Kg              17000      8

Kategori: Minuman
Kode Nama Produk            Harga   Stok
P003 Aqua 600 ml             4000     25
P004 Teh Botol               5000      4
```

### 10.5 Pencarian (menu 2)

```
Masukkan kode produk : P002
Kode     : P002
Nama     : Beras 5 Kg
Kategori : Sembako
Harga    : Rp 75000
Stok     : 10
```

### 10.6 Keranjang (menu 4)

```
---------------- ISI KERANJANG ----------------
No Nama Produk       Harga Jumlah Subtotal
1   Indomie           3500       5      17500
----------------------------------------------
Total Belanja : Rp 17500
```

### 10.7 Stok menipis (menu 10)

```
=== PERINGATAN STOK MENIPIS (stok <= 5) ===
PERINGATAN: P004 - Teh Botol, sisa stok 4
Jumlah produk stok menipis: 1
```

### 10.8 Ringkasan pembayaran dan struk (menu 7)

```
------------ RINGKASAN PEMBAYARAN ------------
Total Belanja : Rp 35000
Diskon (0%)   : Rp 0
Total Bayar   : Rp 35000
Masukkan uang pembayaran (0 = batal): 50000
==============================================
                  MINIMARKET
               STRUK PEMBELIAN
==============================================
Nama Produk       | Jumlah |   Subtotal
----------------------------------------------
Indomie           |      2 |       7000
Aqua 600 ml       |      1 |       4000
Roti              |      3 |      24000
----------------------------------------------
Total Belanja : Rp 35000
Diskon        : Rp 0
Total Bayar   : Rp 35000
Uang Diterima : Rp 50000
Kembalian     : Rp 15000
==============================================
        TERIMA KASIH TELAH BERBELANJA
==============================================
Transaksi berhasil.
```

### 10.9 Laporan penjualan (menu 9)

```
============= LAPORAN PENJUALAN =============
Jumlah transaksi berhasil         : 3
Jumlah barang terjual             : 20
Total omzet (sebelum diskon)      : Rp 272000
Total potongan diskon             : Rp 20800
Total pendapatan (setelah diskon) : Rp 251200
==============================================
```

### 10.10 Ringkasan persediaan (menu 11)

```
============ RINGKASAN PERSEDIAAN ============
Jumlah jenis produk     : 6
Total unit stok         : 92
Nilai persediaan        : Rp 1059000
Jumlah produk menipis   : 0
==============================================
```

## 11. Angka acuan untuk verifikasi

### 11.1 Batas tingkat diskon

| Isi keranjang | Total belanja | Diskon | Potongan | Total bayar |
|---|---|---|---|---|
| Indomie 2, Aqua 1, Roti 3 | 35000 | 0% | 0 | 35000 |
| Beras 1, Gula 1, Aqua 1, Indomie 1 | 99500 | 0% | 0 | 99500 |
| Beras 1, Gula 1, Roti 1 | 100000 | 5% | 5000 | 95000 |
| Beras 2, Teh Botol 2 | 160000 | 5% | 8000 | 152000 |
| Beras 2, Gula 2, Indomie 1, Aqua 3 | 199500 | 5% | 9975 | 189525 |
| Beras 2, Gula 2, Roti 2 | 200000 | 10% | 20000 | 180000 |
| Beras 2, Gula 2, Roti 3 | 208000 | 10% | 20800 | 187200 |

### 11.2 Empat simulasi berurutan (satu sesi program)

Keempat simulasi dijalankan berurutan dalam satu sesi, jadi stok dan laporan melanjutkan hasil sebelumnya.

| Simulasi | Isi | Total bayar | Uang | Kembalian | Perubahan stok |
|---|---|---|---|---|---|
| 1 Normal | Indomie 2, Aqua 1, Roti 3 | 35000 | 50000 | 15000 | Indomie 30 ke 28, Aqua 25 ke 24, Roti 15 ke 12 |
| 2 Diskon 10% | Beras 2, Gula 2, Roti 3 (total belanja 208000, potongan 20800) | 187200 | 200000 | 12800 | Beras 10 ke 8, Gula 8 ke 6, Roti 12 ke 9 |
| 3 Validasi | Teh Botol 3, Indomie 4; uang 20000, 25000, lalu 30000 | 29000 | 30000 | 1000 | Teh Botol 4 ke 1, Indomie 28 ke 24 |
| 4 Stok dan laporan | Tambah stok P004 sebanyak 20, lalu lihat laporan dan ringkasan | - | - | - | Teh Botol 1 ke 21 |

Urutan kejadian Simulasi 3: menu 7 saat keranjang kosong (ditolak), kode P009 (ditolak), P004 jumlah 10 (ditolak, stok 4), P004 jumlah 3 dan P001 jumlah 4 (berhasil, total 29000), uang 20000 (kurang 9000), 25000 (kurang 4000), 30000 (berhasil).

Hasil akhir yang harus cocok:

- Stok: Indomie 24, Beras 8, Aqua 24, Teh Botol 21, Roti 9, Gula 6 (total 92 unit).
- Laporan: 3 transaksi, 20 barang, omzet 272000, diskon 20800, pendapatan 251200.
- Ringkasan: 6 jenis, 92 unit, nilai persediaan 1059000, 0 produk menipis.
- Rekonsiliasi: 1.231.000 - 272.000 + 100.000 = 1.059.000; stok 92 - 20 terjual + 20 tambahan = 92.

## 12. Rencana pengerjaan

Urutan mengikuti hubungan antarfunction: function mandiri lebih dulu, yang bergantung belakangan, integrasi terakhir.

| Tahap | Kegiatan | PJ | Keluaran | Selesai bila |
|---|---|---|---|---|
| 1 | Konfirmasi konsep pendukung ke dosen dan sepakati asumsi | Semua | Keputusan array, string, variabel global | Bagian 3 terisi |
| 2 | Tulis kerangka: konstanta, variabel global, data awal, prototype 20 function (isi kosong) | Anggota 1 | Kerangka yang bisa dikompilasi | `g++` lolos tanpa peringatan; kerangka dibagikan ke semua anggota |
| 3 | Kerjakan function mandiri Modul 2 dan Modul 4 | Anggota 2 dan 4 | Function Modul 2 dan 4 | T01 sampai T05 dan T19 sampai T24 lulus |
| 4 | Kerjakan keranjang | Anggota 3 | Function Modul 3 | T06 sampai T18 lulus |
| 5 | Kerjakan pembayaran dan struk | Anggota 5 | Function Modul 5 | T25 sampai T33 lulus |
| 6 | Kerjakan stok dan laporan | Anggota 6 | Function Modul 6 | T34 sampai T39 lulus |
| 7 | Integrasi menu dan penggabungan kode | Anggota 1 | Program lengkap | `main()` memanggil semua function; T40 sampai T42 lulus |
| 8 | Uji seluruh skenario dan latihan presentasi | Semua | Kolom status terisi | T01 sampai T42 berstatus Lulus atau gagal yang sudah diperbaiki |

Tahap 4, 5, dan 6 bisa berjalan paralel setelah tahap 2. Anggota 5 butuh `cariIndexProduk` dan function Modul 4 untuk menguji alur penuh, jadi pakai stub atau tunggu tahap 3 selesai.

### Konvensi bersama

- Nama function, variabel global, dan konstanta persis seperti bagian 5 dan 6. Itu satu-satunya cara kode enam orang bisa digabung tanpa perubahan.
- Rupiah di terminal tanpa titik pemisah ribuan.
- Tidak menambah fitur di luar 13 fitur utama dan tidak menambah function di luar 20 function tanpa kesepakatan kelompok.
- Pesan terminal memakai teks di bagian 10.1.
- Setiap anggota menjalankan skenario ujinya sendiri dan mencatat hasilnya sebelum menyerahkan kode ke Anggota 1.

## 13. Pembagian tugas

| Anggota | Modul | Function | Fitur | Bobot | Tugas tambahan |
|---|---|---|---|---|---|
| 1 | Menu Utama dan Integrasi | 2 | - | Sedang | Integrasi, uji T40 sampai T42 |
| 2 | Manajemen Produk | 4 | 3 | Sedang | Menyiapkan data produk awal |
| 3 | Keranjang Belanja | 4 | 3 | Tinggi | Uji validasi keranjang |
| 4 | Perhitungan Transaksi | 4 | 2 | Rendah sampai sedang | Uji angka diskon untuk seluruh kelompok |
| 5 | Pembayaran dan Struk | 3 | 2 | Tinggi | Uji alur pembayaran |
| 6 | Stok dan Laporan | 3 | 3 | Sedang | Menyusun contoh laporan untuk presentasi |

Keluaran yang diserahkan tiap anggota:

- **Anggota 1:** kerangka program, `main()` dan menu, program gabungan yang bisa dikompilasi, hasil T40 sampai T42.
- **Anggota 2:** data produk awal di array, empat function, hasil T01 sampai T05.
- **Anggota 3:** array keranjang, empat function, hasil T06 sampai T18 dan T33.
- **Anggota 4:** empat function perhitungan, tabel uji angka, hasil T19 sampai T24.
- **Anggota 5:** tiga function, format struk sesuai bagian 10.8, hasil T25 sampai T33.
- **Anggota 6:** variabel laporan, tiga function, contoh laporan, hasil T34 sampai T39.

## 14. Rencana pengujian (T01 sampai T42)

Pengujian dilakukan setelah coding selesai. Jalankan ulang program sebelum skenario yang bergantung pada data awal (stok awal 30, 10, 25, 4, 15, 8). Isi kolom Status dengan Lulus atau Gagal.

| No. | Fitur | Input | Hasil yang diharapkan | PJ | Status |
|---|---|---|---|---|---|
| T01 | Daftar produk | Menu 1, data awal | Enam produk per kategori (Makanan, Sembako, Minuman) lengkap dengan kode, nama, harga, stok | 2 | Lulus |
| T02 | Pencarian | Kode P002 | Beras 5 Kg, Sembako, Rp75000, stok 10 | 2 | Lulus |
| T03 | Pencarian | Kode P009 | "Kode produk tidak ditemukan!", kembali ke menu | 2 | Lulus |
| T04 | Stok menipis | Menu 10, data awal | Hanya Teh Botol (stok 4); jumlah menipis 1 | 2 | Lulus |
| T05 | Stok menipis | Jual 3 Gula (8 ke 5), menu 10; ulangi pada stok 6 | Stok 5 diperingatkan; stok 6 tidak | 2 | Lulus |
| T06 | Tambah keranjang | P001 jumlah 2 | Berhasil; satu baris Indomie 2 | 3 | Lulus |
| T07 | Tambah keranjang | Kode P009 | "Kode produk tidak terdaftar!"; keranjang tidak berubah | 3 | Lulus |
| T08 | Tambah keranjang | P001 jumlah 0, lalu -1 | "Jumlah harus lebih dari 0!" pada keduanya | 3 | Lulus |
| T09 | Tambah keranjang | P004 jumlah 10 (stok 4) | Pesan melebihi stok; keranjang tidak berubah | 3 | Lulus |
| T10 | Tambah keranjang | P001 jumlah 2, lalu P001 jumlah 3 | Satu baris Indomie jumlah 5, bukan dua baris | 3 | Lulus |
| T11 | Tambah keranjang | P004 jumlah 3, lalu P004 jumlah 2 (stok 4) | Kedua ditolak karena 3 + 2 = 5 lebih dari 4; baris tetap 3 | 3 | Lulus |
| T12 | Lihat keranjang | Indomie 2, Aqua 1, Roti 3; menu 4 | Tiga baris, subtotal 7000, 4000, 24000, total Rp35000 | 3 | Lulus |
| T13 | Lihat keranjang | Menu 4, keranjang kosong | "Keranjang masih kosong." | 3 | Lulus |
| T14 | Ubah jumlah | Indomie 5; ubah P001 menjadi 4 | Jumlah 4; subtotal dan total mengikuti | 3 | Lulus |
| T15 | Ubah jumlah | P004 menjadi 10 (stok 4), atau P001 menjadi 0 | Ditolak dengan pesan sesuai; jumlah lama tetap | 3 | Lulus |
| T16 | Ubah jumlah | P003 yang belum ada di keranjang | "Barang tidak ada di keranjang!" | 3 | Lulus |
| T17 | Hapus barang | Indomie dan Aqua; hapus P001 | Indomie hilang, Aqua jadi baris pertama, total berkurang | 3 | Lulus |
| T18 | Hapus barang | Hapus saat kosong; hapus P005 yang tidak ada | Pesan kesalahan sesuai; keranjang tidak berubah | 3 | Lulus |
| T19 | Subtotal dan total | Indomie 2, Aqua 1, Roti 3 | Subtotal 7000, 4000, 24000; total 35000 | 4 | Lulus |
| T20 | Diskon 0% | Total 99.500 | Diskon 0; total bayar 99.500 | 4 | Lulus |
| T21 | Diskon 5% | Total 100.000 | Diskon 5.000; total bayar 95.000 | 4 | Lulus |
| T22 | Diskon 5% | Total 199.500 | Diskon 9.975; total bayar 189.525 | 4 | Lulus |
| T23 | Diskon 10% | Total 200.000 | Diskon 20.000; total bayar 180.000 | 4 | Lulus |
| T24 | Diskon 10% | Total 208.000 | Diskon 20.800; total bayar 187.200 | 4 | Lulus |
| T25 | Bayar cukup | Total bayar 35.000, uang 50.000 | Kembalian 15.000; berhasil | 5 | Lulus |
| T26 | Bayar uang pas | Total bayar 29.000, uang 29.000 | Kembalian 0; berhasil | 5 | Lulus |
| T27 | Bayar kurang | Total bayar 29.000; uang 20.000, 25.000, lalu 30.000 | Kurang 9.000, kurang 4.000, lalu berhasil kembalian 1.000; stok dan laporan berubah satu kali | 5 | Lulus |
| T28 | Batal bayar | Uang 0 | Dibatalkan; keranjang tetap berisi; stok dan laporan tidak berubah | 5 | Lulus |
| T29 | Bayar keranjang kosong | Menu 7 saat kosong | Pesan keranjang kosong; tidak ada perubahan data | 5 | Lulus |
| T30 | Cetak struk | Selesaikan Indomie 2, Aqua 1, Roti 3 | Struk memuat judul, tiga baris barang, rincian nilai, ucapan terima kasih sesuai format | 5 | Lulus |
| T31 | Kurangi stok | Setelah T30 | Indomie 30 ke 28, Aqua 25 ke 24, Roti 15 ke 12 | 5 | Lulus |
| T32 | Kosongkan keranjang | Menu 4 setelah transaksi berhasil | Keranjang kosong | 5 | Lulus |
| T33 | Stok sebelum dibayar | Indomie 2 ke keranjang, lalu menu 1 | Stok Indomie masih 30 | 3 dan 5 | Lulus |
| T34 | Tambah stok | P004 sebanyak 20 (stok 1) | Stok Teh Botol jadi 21 | 6 | Lulus |
| T35 | Tambah stok | Kode P009; P004 jumlah 0 | Pesan kesalahan; stok tidak berubah | 6 | Lulus |
| T36 | Laporan | Menu 9 sebelum ada transaksi | "Belum ada transaksi berhasil." | 6 | Lulus |
| T37 | Laporan | Setelah tiga transaksi simulasi | 3 transaksi, 20 barang, omzet 272.000, diskon 20.800, pendapatan 251.200 | 6 | Lulus |
| T38 | Laporan | Pembayaran kurang lalu dibatalkan; buka laporan | Angka sama seperti sebelum transaksi yang dibatalkan | 6 | Lulus |
| T39 | Ringkasan stok | Menu 11, data awal | 6 jenis, 92 unit, nilai 1.231.000, menipis 1 | 6 | Lulus |
| T40 | Menu utama | Pilihan 99 | "Pilihan tidak valid!" dan menu tampil lagi | 1 | Lulus |
| T41 | Keluar | Pilihan 0 | Pesan penutup tampil dan program berhenti | 1 | Lulus |
| T42 | Data kembali ke awal | Setelah transaksi, tutup dan jalankan lagi | Stok dan laporan kembali ke data awal | 1 | Lulus |

Cakupan: T01 sampai T39 memetakan ke 13 fitur, T40 sampai T42 ke Modul 1. Seluruh 16 aturan bisnis tercakup.

Hasil akhir (18 Desember 2026): seluruh T01 sampai T42 berstatus Lulus. Regression terakhir menjalankan 110 pemeriksaan pada driver uji fase 3 sampai 6 (tanpa `GAGAL`), kompilasi `g++ kasir.cpp -o kasir -Wall -Wextra` tanpa peringatan, dan keempat simulasi bagian 11.2 lewat menu program nyata menghasilkan angka yang sama dengan modul.

## 15. Kriteria selesai

- [x] Konfirmasi lima konsep pendukung ke dosen sudah dicatat (bagian 3)
- [x] Kerangka dari Anggota 1 sudah dipakai semua anggota
- [x] 20 function ada dengan nama dan parameter sesuai bagian 6 (kerangka fase 2)
- [x] 13 fitur utama berjalan dari menu 1 sampai 11
- [x] Tidak ada class, struct, vector, pointer, file I/O, rekursi, database, atau GUI
- [x] `tampilkanProduk()` memakai nested loop
- [x] Menu memakai do-while dan switch-case
- [x] Program terkompilasi tanpa peringatan
- [x] Program dijalankan dari data awal saat demo
- [x] Empat simulasi (bagian 11.2) menghasilkan angka yang sama dengan modul
- [x] T01 sampai T42 dijalankan, kolom Status terisi, kegagalan dicatat beserta perbaikannya
- [ ] Latihan presentasi: setiap anggota menjelaskan modulnya dengan flowchart (Bab VI modul) dan menjawab dua pertanyaan tentang modul anggota lain; bahan ada di bagian 16

## 16. Persiapan presentasi

- Setiap anggota menjelaskan modulnya sendiri dengan flowchart sebagai alat bantu, sekitar tiga menit per orang.
- Urutan demo: Simulasi 1 (transaksi normal), Simulasi 2 (diskon), Simulasi 3 (validasi), Simulasi 4 (stok dan laporan).
- Jelaskan alur dan alasan keputusan, bukan menghafal baris kode.
- Aliran data antarmodul (Bab V modul) adalah bahan utama pertanyaan silang:
  - Modul 2 ke 3: kode, harga, stok produk
  - Modul 3 ke 4: isi keranjang
  - Modul 4 ke 5: `totalBelanja`, `diskon`, `totalBayar`
  - Modul 5 ke 6: stok yang berkurang dan variabel laporan yang bertambah

Pertanyaan dosen yang paling mungkin dan pokok jawabannya:

| Pertanyaan | Pokok jawaban |
|---|---|
| Mengapa menu memakai do-while? | Menu harus tampil minimal sekali; syarat diperiksa di akhir |
| Mengapa switch-case, bukan if-else bertingkat? | Pilihan berupa nilai tetap 0 sampai 11; `default` menangani tidak valid; `break` mencegah jatuh ke case berikutnya |
| Bagaimana nested loop menampilkan produk per kategori? | Luar per kategori, dalam memeriksa semua produk dan mencetak yang kategorinya sama; 3 x 6 = 18 pemeriksaan |
| Mengapa `cariIndexProduk()` mengembalikan -1? | Index valid mulai 0, jadi -1 aman sebagai tanda tidak ditemukan |
| Mengapa `cariIndexProduk()` dipisah? | Lima function butuh pemeriksaan kode yang sama; ditulis sekali agar konsisten |
| Bagaimana mencegah produk yang sama muncul dua baris? | Telusuri keranjang dulu; bila ada, perbarui jumlah baris itu |
| Mengapa stok dibandingkan dengan jumlah lama + jumlah baru? | Agar total di keranjang tidak melewati stok walau produk ditambah berkali-kali |
| Bagaimana menghapus satu baris dari array? | Geser baris sesudahnya ke kiri dengan for, kurangi `jumlahItemKeranjang` |
| Mengapa stok tidak dikurangi saat masuk keranjang? | Pelanggan belum membayar; pembatalan tidak boleh merusak persediaan |
| Mengapa diskon diperiksa dari tingkat tertinggi? | Total 250.000 memenuhi 100.000 ke atas dan 200.000 ke atas; bila 100.000 dulu, salah dapat 5% |
| Mengapa `int` untuk rupiah? | Tanpa desimal pada soal ini; hitungan sederhana tanpa kesalahan pembulatan |
| Kapan stok dikurangi? | Hanya setelah uang dinyatakan cukup |
| Mengapa struk dicetak sebelum keranjang dikosongkan? | Struk membaca isi keranjang |
| Bagaimana laporan diakumulasi? | Setiap pembayaran sah menambah variabel laporan; `laporanPenjualan()` hanya membaca |
| Rumus total pendapatan? | Total omzet dikurangi total diskon: 272.000 - 20.800 = 251.200 |
| Bagaimana nilai persediaan dihitung? | Untuk tiap produk harga dikali stok, lalu dijumlahkan |
| Mengapa data hilang saat program ditutup? | Data hanya ada di variabel dan array di memori |
