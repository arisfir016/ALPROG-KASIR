#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAKS_PRODUK = 20;
const int MAKS_KERANJANG = 20;
const int JUMLAH_KATEGORI = 3;
const int BATAS_MENIPIS = 5;

string kodeProduk[MAKS_PRODUK] = {"P001", "P002", "P003", "P004", "P005", "P006"};
string namaProduk[MAKS_PRODUK] = {"Indomie", "Beras 5 Kg", "Aqua 600 ml", "Teh Botol", "Roti", "Gula 1 Kg"};
string kategoriProduk[MAKS_PRODUK] = {"Makanan", "Sembako", "Minuman", "Minuman", "Makanan", "Sembako"};
int hargaProduk[MAKS_PRODUK] = {3500, 75000, 4000, 5000, 8000, 17000};
int stokProduk[MAKS_PRODUK] = {30, 10, 25, 4, 15, 8};
int jumlahProduk = 6;

string daftarKategori[JUMLAH_KATEGORI] = {"Makanan", "Sembako", "Minuman"};
int jumlahKategori = 3;

int indexKeranjang[MAKS_KERANJANG];
int jumlahKeranjang[MAKS_KERANJANG];
int jumlahItemKeranjang = 0;

int jumlahTransaksi = 0;
int totalBarangTerjual = 0;
int totalOmzet = 0;
int totalDiskon = 0;
int totalPendapatan = 0;

int main();
void tampilkanMenuUtama();
void tampilkanProduk();
void cariProduk();
void tampilkanStokMenipis();
int cariIndexProduk(string kode);
void tambahKeKeranjang();
void lihatKeranjang();
void ubahJumlahBarang();
void hapusBarang();
int hitungSubtotal(int harga, int jumlah);
int hitungTotal();
int hitungDiskon(int totalBelanja);
int hitungTotalBayar(int totalBelanja, int diskon);
void prosesPembayaran();
void cetakStruk(int totalBelanja, int diskon, int totalBayar, int uangPembayaran, int kembalian);
void kosongkanKeranjang();
void tambahStok();
void laporanPenjualan();
void tampilkanRingkasanStok();

// ===== MODUL 1 =====

int main()
{
    int pilihan;
    do
    {
        tampilkanMenuUtama();
        cin >> pilihan;
        switch (pilihan)
        {
            case 1:
                tampilkanProduk();
                break;
            case 2:
                cariProduk();
                break;
            case 3:
                tambahKeKeranjang();
                break;
            case 4:
                lihatKeranjang();
                break;
            case 5:
                ubahJumlahBarang();
                break;
            case 6:
                hapusBarang();
                break;
            case 7:
                prosesPembayaran();
                break;
            case 8:
                tambahStok();
                break;
            case 9:
                laporanPenjualan();
                break;
            case 10:
                tampilkanStokMenipis();
                break;
            case 11:
                tampilkanRingkasanStok();
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!" << endl;
                break;
        }
    } while (pilihan != 0);

    cout << "Terima kasih. Program selesai." << endl;
    return 0;
}

void tampilkanMenuUtama()
{
    cout << "==============================================" << endl;
    cout << "   MINIMARKET - KASIR DAN INVENTARIS" << endl;
    cout << "==============================================" << endl;
    cout << " 1. Tampilkan Daftar Produk" << endl;
    cout << " 2. Cari Produk" << endl;
    cout << " 3. Tambah Barang ke Keranjang" << endl;
    cout << " 4. Lihat Keranjang" << endl;
    cout << " 5. Ubah Jumlah Barang" << endl;
    cout << " 6. Hapus Barang dari Keranjang" << endl;
    cout << " 7. Pembayaran dan Cetak Struk" << endl;
    cout << " 8. Tambah Stok Barang" << endl;
    cout << " 9. Laporan Penjualan" << endl;
    cout << "10. Peringatan Stok Menipis" << endl;
    cout << "11. Ringkasan Persediaan Stok" << endl;
    cout << " 0. Keluar" << endl;
    cout << "==============================================" << endl;
    cout << "Pilihan Anda: ";
}

// ===== MODUL 2 =====

void tampilkanProduk()
{
    cout << "============== DAFTAR PRODUK ==============" << endl;
    for (int i = 0; i < jumlahKategori; i++)
    {
        cout << endl;
        cout << "Kategori: " << daftarKategori[i] << endl;
        cout << left << setw(6) << "Kode" << setw(20) << "Nama Produk"
             << setw(8) << "Harga" << "Stok" << endl;
        for (int j = 0; j < jumlahProduk; j++)
        {
            if (kategoriProduk[j] == daftarKategori[i])
            {
                cout << left << setw(6) << kodeProduk[j] << setw(20) << namaProduk[j]
                     << setw(8) << hargaProduk[j] << stokProduk[j] << endl;
            }
        }
    }
}

void cariProduk()
{
    string kode;
    cout << "Masukkan kode produk : ";
    cin >> kode;
    int idx = cariIndexProduk(kode);
    if (idx == -1)
    {
        cout << "Kode produk tidak ditemukan!" << endl;
    }
    else
    {
        cout << "Kode     : " << kodeProduk[idx] << endl;
        cout << "Nama     : " << namaProduk[idx] << endl;
        cout << "Kategori : " << kategoriProduk[idx] << endl;
        cout << "Harga    : Rp " << hargaProduk[idx] << endl;
        cout << "Stok     : " << stokProduk[idx] << endl;
    }
}

void tampilkanStokMenipis()
{
    cout << "=== PERINGATAN STOK MENIPIS (stok <= 5) ===" << endl;
    int jumlahMenipis = 0;
    for (int i = 0; i < jumlahProduk; i++)
    {
        if (stokProduk[i] <= BATAS_MENIPIS)
        {
            cout << "PERINGATAN: " << kodeProduk[i] << " - " << namaProduk[i]
                 << ", sisa stok " << stokProduk[i] << endl;
            jumlahMenipis++;
        }
    }
    if (jumlahMenipis == 0)
    {
        cout << "Semua stok aman." << endl;
    }
    else
    {
        cout << "Jumlah produk stok menipis: " << jumlahMenipis << endl;
    }
}

int cariIndexProduk(string kode)
{
    for (int i = 0; i < jumlahProduk; i++)
    {
        if (kodeProduk[i] == kode)
        {
            return i;
        }
    }
    return -1;
}

// ===== MODUL 3 =====

void tambahKeKeranjang()
{
    string kode;
    cout << "Masukkan kode produk : ";
    cin >> kode;
    int idx = cariIndexProduk(kode);
    if (idx == -1)
    {
        cout << "Kode produk tidak terdaftar!" << endl;
        return;
    }

    int jumlah;
    cout << "Masukkan jumlah pembelian: ";
    cin >> jumlah;
    if (jumlah <= 0)
    {
        cout << "Jumlah harus lebih dari 0!" << endl;
        return;
    }

    int posisi = -1;
    int jumlahLama = 0;
    for (int i = 0; i < jumlahItemKeranjang; i++)
    {
        if (indexKeranjang[i] == idx)
        {
            posisi = i;
            jumlahLama = jumlahKeranjang[i];
        }
    }

    if (jumlahLama + jumlah > stokProduk[idx])
    {
        cout << "Jumlah melebihi stok! Stok tersedia: " << stokProduk[idx]
             << ", sudah di keranjang: " << jumlahLama << endl;
        return;
    }

    if (posisi == -1)
    {
        indexKeranjang[jumlahItemKeranjang] = idx;
        jumlahKeranjang[jumlahItemKeranjang] = jumlah;
        jumlahItemKeranjang++;
    }
    else
    {
        jumlahKeranjang[posisi] = jumlahLama + jumlah;
    }
    cout << "Barang berhasil dimasukkan ke keranjang." << endl;
}

void lihatKeranjang()
{
    if (jumlahItemKeranjang == 0)
    {
        cout << "Keranjang masih kosong." << endl;
        return;
    }

    cout << "---------------- ISI KERANJANG ----------------" << endl;
    cout << left << setw(4) << "No" << setw(20) << "Nama Produk" << setw(8) << "Harga"
         << setw(8) << "Jumlah" << "Subtotal" << endl;
    for (int i = 0; i < jumlahItemKeranjang; i++)
    {
        int subtotal = hitungSubtotal(hargaProduk[indexKeranjang[i]], jumlahKeranjang[i]);
        cout << left << setw(4) << i + 1 << setw(20) << namaProduk[indexKeranjang[i]]
             << setw(8) << hargaProduk[indexKeranjang[i]] << setw(8) << jumlahKeranjang[i]
             << subtotal << endl;
    }
    cout << "----------------------------------------------" << endl;
    cout << "Total Belanja : Rp " << hitungTotal() << endl;
}

void ubahJumlahBarang()
{
    if (jumlahItemKeranjang == 0)
    {
        cout << "Keranjang masih kosong." << endl;
        return;
    }

    string kode;
    cout << "Masukkan kode produk : ";
    cin >> kode;
    int idx = cariIndexProduk(kode);
    if (idx == -1)
    {
        cout << "Kode produk tidak terdaftar!" << endl;
        return;
    }

    int posisi = -1;
    for (int i = 0; i < jumlahItemKeranjang; i++)
    {
        if (indexKeranjang[i] == idx)
        {
            posisi = i;
        }
    }
    if (posisi == -1)
    {
        cout << "Barang tidak ada di keranjang!" << endl;
        return;
    }

    int jumlah;
    cout << "Masukkan jumlah baru : ";
    cin >> jumlah;
    if (jumlah <= 0)
    {
        cout << "Jumlah harus lebih dari 0!" << endl;
        return;
    }
    if (jumlah > stokProduk[idx])
    {
        cout << "Jumlah melebihi stok! Stok tersedia: " << stokProduk[idx]
             << ", sudah di keranjang: " << jumlahKeranjang[posisi] << endl;
        return;
    }

    jumlahKeranjang[posisi] = jumlah;
    cout << "Jumlah barang berhasil diubah." << endl;
}

void hapusBarang()
{
    if (jumlahItemKeranjang == 0)
    {
        cout << "Keranjang masih kosong." << endl;
        return;
    }

    string kode;
    cout << "Masukkan kode produk : ";
    cin >> kode;
    int idx = cariIndexProduk(kode);
    if (idx == -1)
    {
        cout << "Kode produk tidak terdaftar!" << endl;
        return;
    }

    int posisi = -1;
    for (int i = 0; i < jumlahItemKeranjang; i++)
    {
        if (indexKeranjang[i] == idx)
        {
            posisi = i;
        }
    }
    if (posisi == -1)
    {
        cout << "Barang tidak ada di keranjang!" << endl;
        return;
    }

    for (int i = posisi; i < jumlahItemKeranjang - 1; i++)
    {
        indexKeranjang[i] = indexKeranjang[i + 1];
        jumlahKeranjang[i] = jumlahKeranjang[i + 1];
    }
    jumlahItemKeranjang--;
    cout << "Barang berhasil dihapus dari keranjang." << endl;
    lihatKeranjang();
}

// ===== MODUL 4 =====

int hitungSubtotal(int harga, int jumlah)
{
    return harga * jumlah;
}

int hitungTotal()
{
    int total = 0;
    for (int i = 0; i < jumlahItemKeranjang; i++)
    {
        total = total + hitungSubtotal(hargaProduk[indexKeranjang[i]], jumlahKeranjang[i]);
    }
    return total;
}

int hitungDiskon(int totalBelanja)
{
    int persen = 0;
    if (totalBelanja >= 200000)
    {
        persen = 10;
    }
    else
    {
        if (totalBelanja >= 100000)
        {
            persen = 5;
        }
    }
    return totalBelanja * persen / 100;
}

int hitungTotalBayar(int totalBelanja, int diskon)
{
    return totalBelanja - diskon;
}

// ===== MODUL 5 =====

void prosesPembayaran()
{
    if (jumlahItemKeranjang == 0)
    {
        cout << "Keranjang kosong, transaksi tidak dapat diproses!" << endl;
        return;
    }

    int totalBelanja = hitungTotal();
    int diskon = hitungDiskon(totalBelanja);
    int totalBayar = hitungTotalBayar(totalBelanja, diskon);
    int persenDiskon = diskon * 100 / totalBelanja;

    cout << "------------ RINGKASAN PEMBAYARAN ------------" << endl;
    cout << "Total Belanja : Rp " << totalBelanja << endl;
    cout << "Diskon (" << persenDiskon << "%)   : Rp " << diskon << endl;
    cout << "Total Bayar   : Rp " << totalBayar << endl;

    int uangPembayaran;
    cout << "Masukkan uang pembayaran (0 = batal): ";
    cin >> uangPembayaran;

    while (uangPembayaran > 0)
    {
        if (uangPembayaran >= totalBayar)
        {
            int kembalian = uangPembayaran - totalBayar;

            for (int i = 0; i < jumlahItemKeranjang; i++)
            {
                stokProduk[indexKeranjang[i]] = stokProduk[indexKeranjang[i]] - jumlahKeranjang[i];
            }

            jumlahTransaksi++;
            for (int i = 0; i < jumlahItemKeranjang; i++)
            {
                totalBarangTerjual = totalBarangTerjual + jumlahKeranjang[i];
            }
            totalOmzet = totalOmzet + totalBelanja;
            totalDiskon = totalDiskon + diskon;
            totalPendapatan = totalOmzet - totalDiskon;

            cetakStruk(totalBelanja, diskon, totalBayar, uangPembayaran, kembalian);
            kosongkanKeranjang();
            cout << "Transaksi berhasil." << endl;
            break;
        }

        cout << "Uang kurang Rp " << totalBayar - uangPembayaran
             << ". Silakan masukkan ulang." << endl;
        cout << "Masukkan uang pembayaran (0 = batal): ";
        cin >> uangPembayaran;
    }

    if (uangPembayaran <= 0)
    {
        cout << "Pembayaran dibatalkan. Stok dan laporan tidak berubah." << endl;
    }
}

void cetakStruk(int totalBelanja, int diskon, int totalBayar, int uangPembayaran, int kembalian)
{
    cout << "==============================================" << endl;
    cout << "                  MINIMARKET" << endl;
    cout << "               STRUK PEMBELIAN" << endl;
    cout << "==============================================" << endl;
    cout << left << setw(20) << "Nama Produk" << "|" << right << setw(7) << "Jumlah"
         << " |" << right << setw(11) << "Subtotal" << endl;
    cout << "----------------------------------------------" << endl;
    for (int i = 0; i < jumlahItemKeranjang; i++)
    {
        int subtotal = hitungSubtotal(hargaProduk[indexKeranjang[i]], jumlahKeranjang[i]);
        cout << left << setw(20) << namaProduk[indexKeranjang[i]] << "|"
             << right << setw(7) << jumlahKeranjang[i] << " |"
             << right << setw(11) << subtotal << endl;
    }
    cout << "----------------------------------------------" << endl;
    cout << "Total Belanja : Rp " << totalBelanja << endl;
    cout << "Diskon        : Rp " << diskon << endl;
    cout << "Total Bayar   : Rp " << totalBayar << endl;
    cout << "Uang Diterima : Rp " << uangPembayaran << endl;
    cout << "Kembalian     : Rp " << kembalian << endl;
    cout << "==============================================" << endl;
    cout << "        TERIMA KASIH TELAH BERBELANJA" << endl;
    cout << "==============================================" << endl;
}

void kosongkanKeranjang()
{
    jumlahItemKeranjang = 0;
}

// ===== MODUL 6 =====

void tambahStok()
{
    string kode;
    cout << "Masukkan kode produk : ";
    cin >> kode;
    int idx = cariIndexProduk(kode);
    if (idx == -1)
    {
        cout << "Kode produk tidak terdaftar!" << endl;
        return;
    }

    int jumlah;
    cout << "Masukkan jumlah stok tambahan: ";
    cin >> jumlah;
    if (jumlah <= 0)
    {
        cout << "Jumlah harus lebih dari 0!" << endl;
        return;
    }

    stokProduk[idx] = stokProduk[idx] + jumlah;
    cout << "Stok " << namaProduk[idx] << " sekarang: " << stokProduk[idx] << endl;
}

void laporanPenjualan()
{
    if (jumlahTransaksi == 0)
    {
        cout << "Belum ada transaksi berhasil." << endl;
        return;
    }

    cout << "============ LAPORAN PENJUALAN =============" << endl;
    cout << left << setw(34) << "Jumlah transaksi berhasil" << ": " << jumlahTransaksi << endl;
    cout << left << setw(34) << "Jumlah barang terjual" << ": " << totalBarangTerjual << endl;
    cout << left << setw(34) << "Total omzet (sebelum diskon)" << ": Rp " << totalOmzet << endl;
    cout << left << setw(34) << "Total potongan diskon" << ": Rp " << totalDiskon << endl;
    cout << left << setw(34) << "Total pendapatan (setelah diskon)" << ": Rp " << totalPendapatan << endl;
    cout << "==============================================" << endl;
}

void tampilkanRingkasanStok()
{
    int totalUnit = 0;
    int nilaiPersediaan = 0;
    int jumlahMenipis = 0;
    for (int i = 0; i < jumlahProduk; i++)
    {
        totalUnit = totalUnit + stokProduk[i];
        nilaiPersediaan = nilaiPersediaan + hargaProduk[i] * stokProduk[i];
        if (stokProduk[i] <= BATAS_MENIPIS)
        {
            jumlahMenipis++;
        }
    }

    cout << "============ RINGKASAN PERSEDIAAN ============" << endl;
    cout << left << setw(24) << "Jumlah jenis produk" << ": " << jumlahProduk << endl;
    cout << left << setw(24) << "Total unit stok" << ": " << totalUnit << endl;
    cout << left << setw(24) << "Nilai persediaan" << ": Rp " << nilaiPersediaan << endl;
    cout << left << setw(24) << "Jumlah produk menipis" << ": " << jumlahMenipis << endl;
    cout << "==============================================" << endl;
}
