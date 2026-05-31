#include <iostream>

using namespace std;

// ====Kelompok 5====
// Mahzar Alam - 255150300111012
// Zidane Zulfanali Hafid - 255150300111012
// Muthiara Maharani Safvitri - 255150307111025
// Muahmmad Faiz Zaidan - 255150307111029


//====HELPER FUNCTION String====
bool isStringEqual(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) return false;
        i++;
    }
    return str1[i] == str2[i];
}

void copyString(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int getLength(const char* str) {
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

// ====STRUCT DATA====
struct Sensor {
    float temp, noise, humidity;
    int airQuality;
    bool smoke;
};

struct User {
    char id[50], name[100];
    Sensor sensor;
    int score;
    User* next;
};

// Head dari Single Linked List
User* head = NULL;

// ====Validasi Function dan Logic====

bool isIdExist(const char* id) {
    User* curr = head;
    while (curr != NULL) {
        if (isStringEqual(curr->id, id)) return true;
        curr = curr->next;
    }
    return false;
}

bool validasiSensor(Sensor s) {
    if (s.temp < -10 || s.temp > 50) { cout << "[Error] Temp di luar range (-10 sd 50)\n"; return false; }
    if (s.humidity < 0 || s.humidity > 100) { cout << "[Error] Humidity di luar range (0 sd 100)\n"; return false; }
    if (s.airQuality < 0 || s.airQuality > 500) { cout << "[Error] Air Quality di luar range (0 sd 500)\n"; return false; }
    if (s.smoke != 0 && s.smoke != 1) { cout << "[Error] Smoke harus 0 atau 1\n"; return false; }
    if (s.noise < 0 || s.noise > 120) { cout << "[Error] Noise di luar range (0 sd 120)\n"; return false; }
    return true;
}

int hitungScore(Sensor s) {
    int ideal = 0;
    if (s.temp >= 20 && s.temp <= 27) ideal++;
    if (s.humidity >= 40 && s.humidity <= 60) ideal++;
    if (s.airQuality >= 0 && s.airQuality <= 50) ideal++;
    if (s.smoke == 0) ideal++;
    if (s.noise >= 30 && s.noise <= 55) ideal++;
    return (ideal * 100) / 5;
}

int getWilayah(const char* id) {
    if (id[0] == '0' && id[1] == '1' && id[2] == '2') return 1;
    if (id[0] == '0' && id[1] == '1' && id[2] == '4') return 2;
    if (id[0] == '0' && id[1] == '2' && id[2] == '9') return 3;
    if (id[0] == '0' && id[1] == '2' && id[2] == '5') return 4;
    return 5;
}

// ====Function 1: Menambahkan User====
// Muthiara Maharani Safvitri - 255150307111025
void addUser() {
    char id[50];
    cout << "\nMasukkan User ID: "; cin >> id;

    if (getLength(id) < 4) {
        cout << "[Error] User ID minimal 4 digit!\n";
        return;
    }

    if (isIdExist(id)) {
        cout << "[Error] User ID sudah ada di database!\n";
        return;
    }

    char name[100];
    cout << "Masukkan Nama: ";
    cin.ignore();
    cin.getline(name, 100);

    Sensor s;
    cout << "Temp (-10 - 50): "; cin >> s.temp;
    cout << "Humidity (0 - 100): "; cin >> s.humidity;
    cout << "Air Quality (0 - 500): "; cin >> s.airQuality;
    cout << "Smoke (0/1): "; cin >> s.smoke;
    cout << "Noise (0 - 120): "; cin >> s.noise;

    // Edge Case: Validasi Input Sensor
    if (!validasiSensor(s)) return;

    // Alokasi memori dinamis untuk Node baru
    User* newUser = new User;
    copyString(newUser->id, id);
    copyString(newUser->name, name);
    newUser->sensor = s;
    newUser->score = hitungScore(s);
    newUser->next = NULL;

    // Push ke Linked List (Add Last)
    if (head == NULL) {
        head = newUser;
    } else {
        User* curr = head;
        while(curr->next != NULL) curr = curr->next;
        curr->next = newUser;
    }

    cout << "\nBerhasil menambahkan pelanggan baru\n";
    cout << "User ID\t\t : " << newUser->id << "\n";
    cout << "Nama Pelanggan\t : " << newUser->name << "\n";
    cout << "Monitoring Score : " << newUser->score << "%\n";
}

// ====Function 2: Mencari User====
// Zidane Zulfanali Hafid - 255150300111012
void searchUser() {
    char id[50];
    cout << "\nCari ID: "; cin >> id;

    User* curr = head;
    while(curr != NULL) {
        if (isStringEqual(curr->id, id)) {
            cout << "\nUser ditemukan\n";
            cout << "User ID\t\t: " << curr->id << "\n";
            cout << "Nama Pelanggan\t: " << curr->name << "\n";
            cout << "Monitoring Score: " << curr->score << "%\n";
            cout << "Temperature\t: " << curr->sensor.temp << "\n";
            cout << "Humidity\t: " << curr->sensor.humidity << "\n";
            cout << "Air Quality\t: " << curr->sensor.airQuality << "\n";
            cout << "Smoke\t\t: " << curr->sensor.smoke << "\n";
            cout << "Noise\t\t: " << curr->sensor.noise << "\n";
            return;
        }
        curr = curr->next;
    }
    cout << "User tidak ditemukan\n";
}

// ====Function 3: Memperbarui Data User====
// Zidane Zulfanali Hafid - 255150301111014
void updateUser() {
    char id[50];
    cout << "\nUpdate ID: "; cin >> id;

    User* curr = head;
    while(curr != NULL) {
        if (isStringEqual(curr->id, id)) {
            cout << "User found\n";
            char name[100];
            cout << "Nama Baru: ";
            cin.ignore();
            cin.getline(name, 100);

            Sensor s;
            cout << "Temp: "; cin >> s.temp;
            cout << "Humidity: "; cin >> s.humidity;
            cout << "Air Quality: "; cin >> s.airQuality;
            cout << "Smoke: "; cin >> s.smoke;
            cout << "Noise: "; cin >> s.noise;

            if(!validasiSensor(s)) return;

            copyString(curr->name, name);
            curr->sensor = s;
            curr->score = hitungScore(s);

            cout << "New Monitoring Score: " << curr->score << "%\n";
            return;
        }
        curr = curr->next;
    }
    cout << "User not found\n";
}

// ====Function 4: Menghapus User====
// Muahmmad Faiz Zaidan - 255150307111029
void deleteUser() {
    char id[50];
    cout << "\nHapus ID: "; cin >> id;

    User* curr = head;
    User* prev = NULL;

    while(curr != NULL) {
        if (isStringEqual(curr->id, id)) {
            if (prev == NULL) head = curr->next;
            else prev->next = curr->next;

            delete curr;
            cout << "User dengan ID " << id << " berhasil dihapus dari sistem\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "User not found\n";
}

// ====Function 5: Tampilkan Peringkat Laporan (Show)====
// Mahzar Alam - 255150300111012
void showRanking() {
    int count = 0;
    User* curr = head;
    while(curr != NULL) { count++; curr = curr->next; }

    if (count == 0) {
        cout << "\n[Error] Data pelanggan masih kosong!\n";
        return;
    }

    // Menggunakan array of pointers sementara untuk mempermudah Bubble Sort
    User** arr = new User*[count];
    curr = head;
    for (int i = 0; i < count; i++) {
        arr[i] = curr;
        curr = curr->next;
    }

    // BUBBLE SORT ASCENDING berdasarkan Monitoring Score
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j]->score > arr[j+1]->score) {
                User* temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }

    // Kalkulasi Statistik
    int sumScore = 0;
    int idlUser = 0, nIdlUser = 0;
    int idlTemp = 0, idlHum = 0, idlAir = 0, idlSmoke = 0, idlNoise = 0;

    for (int i = 0; i < count; i++) {
        sumScore += arr[i]->score;
        if (arr[i]->score == 100) idlUser++;
        else nIdlUser++;

        Sensor s = arr[i]->sensor;
        if (s.temp >= 20 && s.temp <= 27) idlTemp++;
        if (s.humidity >= 40 && s.humidity <= 60) idlHum++;
        if (s.airQuality >= 0 && s.airQuality <= 50) idlAir++;
        if (s.smoke == 0) idlSmoke++;
        if (s.noise >= 30 && s.noise <= 55) idlNoise++;
    }

    int avgScore = sumScore / count;

    // Cetak Laporan
    cout << "\n====================================\n";
    cout << "LAPORAN MONITORING IOT\n";
    cout << "====================================\n";
    cout << "Statistik Monitoring\n";
    cout << "Jumlah User Dengan Pembacaan Ideal\t : " << idlUser << "\n";
    cout << "Jumlah User Dengan Pembacaan Tidak Ideal : " << nIdlUser << "\n";
    cout << "Total Pelanggan\t\t\t\t : " << count << "\n";
    cout << "Rata-rata Score\t\t\t\t : " << avgScore << "%\n";
    cout << "====================================\n";
    cout << "Rekap Sensor (Jumlah Rumah Ideal)\n";
    cout << "Temperature\t: " << idlTemp << " rumah\n";
    cout << "Humidity\t: " << idlHum << " rumah\n";
    cout << "Air Quality\t: " << idlAir << " rumah\n";
    cout << "Smoke\t\t: " << idlSmoke << " rumah\n";
    cout << "Noise\t\t: " << idlNoise << " rumah\n";
    cout << "====================================\n";

    for (int i = 0; i < count; i++) {
        cout << "Peringkat " << i + 1 << "\n";
        cout << "User ID: " << arr[i]->id << "\n";
        cout << "Nama Pelanggan: " << arr[i]->name << "\n";
        cout << "Monitoring Score: " << arr[i]->score << "%\n";
        cout << "Wilayah: " << getWilayah(arr[i]->id) << "\n";
        cout << "Data Sensor\n";
        cout << "*Temp: " << arr[i]->sensor.temp << "C\n";
        cout << "*Humidity: " << arr[i]->sensor.humidity << "%\n";
        cout << "*Air Quality: " << arr[i]->sensor.airQuality << "\n";
        cout << "*Smoke: " << arr[i]->sensor.smoke << "\n";
        cout << "*Noise: " << arr[i]->sensor.noise << " dB\n";
        cout << "====================================\n";
    }

    // Membersihkan alokasi memori array pointer sementara
    delete[] arr;
}

int main() {
    int pilihan;
    do {
        cout << "\n=== SISTEM MONITORING IOT SMART HOME ===\n";
        cout << "1. Menambahkan User\n";
        cout << "2. Mencari User\n";
        cout << "3. Memperbarui Data User\n";
        cout << "4. Menghapus User\n";
        cout << "5. Tampilkan Peringkat Laporan (Show)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        switch(pilihan) {
            case 1: addUser(); break;
            case 2: searchUser(); break;
            case 3: updateUser(); break;
            case 4: deleteUser(); break;
            case 5: showRanking(); break;
            case 0: cout << "Keluar dari program...\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while(pilihan != 0);

    // Dealokasi memori Linked List sebelum program berakhir (Mencegah Memory Leak)
    User* curr = head;
    while(curr != NULL) {
        User* temp = curr;
        curr = curr->next;
        delete temp;
    }

    return 0;
}
