#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

struct PatientCategory {
    string name;
    long long registrationFee;
    long long examinationFee;
    long long roomFee;
};

PatientCategory getPatientCategory(int code) {
    switch (code) {
        case 1:
            return {"BPJS", 20000, 100000, 350000};
        case 2:
            return {"Umum", 30000, 150000, 450000};
        case 3:
            return {"Asuransi", 50000, 200000, 850000};
        default:
            return {"", 0, 0, 0};
    }
}

double getRoomChargeRate(int stayDays) {
    if (stayDays > 10) {
        return 0.50;
    }
    if (stayDays > 8) {
        return 0.40;
    }
    if (stayDays > 6) {
        return 0.30;
    }
    if (stayDays > 4) {
        return 0.20;
    }
    return 0.10;
}

void printCurrency(const string& label, long long amount) {
    cout << left << setw(22) << label << ": Rp" << amount << '\n';
}

int main() {
    char repeat = 'Y';

    while (repeat == 'Y' || repeat == 'y') {
        string patientName;
        int categoryCode = 0;
        int stayDays = 0;

        cout << "\n========================================\n";
        cout << "        SISTEM PEMBAYARAN KLINIK        \n";
        cout << "========================================\n";

        cout << "Nama pasien: ";
        getline(cin >> ws, patientName);

        cout << "\nPilih status pasien:\n";
        cout << "1. Pasien BPJS\n";
        cout << "2. Pasien Umum\n";
        cout << "3. Pasien Asuransi\n";
        cout << "Kode status [1-3]: ";
        cin >> categoryCode;

        PatientCategory category = getPatientCategory(categoryCode);
        if (category.name.empty()) {
            cout << "Kode status tidak valid.\n";
        } else {
            cout << "Lama menginap (hari): ";
            cin >> stayDays;

            if (stayDays < 1) {
                cout << "Lama menginap harus minimal 1 hari.\n";
            } else {
                const double roomChargeRate = getRoomChargeRate(stayDays);
                const long long adjustedRoomFee =
                    static_cast<long long>(category.roomFee * roomChargeRate);
                const long long total = category.registrationFee +
                                        category.examinationFee +
                                        adjustedRoomFee;

                cout << "\n------------- RINCIAN BIAYA ------------\n";
                cout << "Nama pasien          : " << patientName << '\n';
                cout << "Status pasien        : " << category.name << '\n';
                cout << "Lama menginap        : " << stayDays << " hari\n";
                printCurrency("Biaya pendaftaran", category.registrationFee);
                printCurrency("Biaya pemeriksaan", category.examinationFee);
                printCurrency("Biaya kamar", adjustedRoomFee);
                cout << "----------------------------------------\n";
                printCurrency("Total pembayaran", total);

                long long payment = 0;
                do {
                    cout << "Masukkan pembayaran  : Rp";
                    cin >> payment;
                    if (payment < total) {
                        cout << "Pembayaran kurang Rp" << (total - payment)
                             << ". Silakan masukkan kembali.\n";
                    }
                } while (payment < total);

                printCurrency("Kembalian", payment - total);
            }
        }

        cout << "\nInput transaksi lain? [Y/N]: ";
        cin >> repeat;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            repeat = 'N';
        }
    }

    cout << "\nTerima kasih.\n";
    return 0;
}
