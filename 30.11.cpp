#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

struct Ngay {
    int ngay, thang, nam;
};

struct HangHoa {
    string maHang;
    string tenHang;
    Ngay ngayXuat;
    double giaXuat;
};

void nhapMang(HangHoa a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap hang hoa thu " << i + 1 << " ---\n";
        cout << "Ma hang hoa  : ";
        getline(cin, a[i].maHang);
        cout << "Ten hang hoa : ";
        getline(cin, a[i].tenHang);

        char c;
        cout << "Ngay xuat (dd/mm/yyyy): ";
        cin >> a[i].ngayXuat.ngay >> c >> a[i].ngayXuat.thang >> c >> a[i].ngayXuat.nam;

        cout << "Gia xuat (trieu dong): ";
        cin >> a[i].giaXuat;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void xuatMang(const HangHoa a[], int n) {
    cout << "\n" << left
         << setw(6)  << "STT"
         << setw(12) << "Ma hang"
         << setw(25) << "Ten hang"
         << setw(14) << "Ngay xuat"
         << setw(12) << "Gia (trieu)" << "\n";
    cout << string(69, '-') << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(6)  << i + 1
             << setw(12) << a[i].maHang
             << setw(25) << a[i].tenHang;
        cout << setfill('0') << right
             << setw(2) << a[i].ngayXuat.ngay << "/"
             << setw(2) << a[i].ngayXuat.thang << "/"
             << setw(4) << a[i].ngayXuat.nam
             << setfill(' ') << left << "    ";
        cout << setw(12) << a[i].giaXuat << "\n";
    }
}

void quickSort(HangHoa a[], int left, int right) {
    if (left >= right) return;

    double pivot = a[(left + right) / 2].giaXuat;
    int i = left, j = right;

    while (i <= j) {
        while (a[i].giaXuat < pivot) i++;
        while (a[j].giaXuat > pivot) j--;
        if (i <= j) {
            HangHoa tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
            i++;
            j--;
        }
    }
    quickSort(a, left, j);
    quickSort(a, i, right);
}

void timKiemGia(const HangHoa a[], int n, double X) {
    int low = 0, high = n - 1, first = -1;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (a[mid].giaXuat == X) {
            first = mid;
            high = mid - 1;
        } else if (a[mid].giaXuat < X) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (first == -1) {
        cout << "\nKhong tim thay hang hoa nao co gia xuat = " << X << " trieu dong.\n";
        return;
    }

    int last = first;
    while (last + 1 < n && a[last + 1].giaXuat == X) last++;

    cout << "\nCac hang hoa co gia xuat = " << X << " trieu dong:";
    xuatMang(a + first, last - first + 1);
}

int main() {
    int n;
    do {
        cout << "Nhap so luong hang hoa n: ";
        cin >> n;
    } while (n <= 0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    HangHoa* a = new HangHoa[n];

    nhapMang(a, n);
    cout << "\n===== DANH SACH HANG HOA VUA NHAP =====";
    xuatMang(a, n);

    quickSort(a, 0, n - 1);
    cout << "\n===== DANH SACH SAU KHI SAP XEP TANG DAN THEO GIA =====";
    xuatMang(a, n);

    double X;
    cout << "\nNhap gia xuat X can tim (trieu dong): ";
    cin >> X;
    timKiemGia(a, n, X);

    delete[] a;
    return 0;
}
