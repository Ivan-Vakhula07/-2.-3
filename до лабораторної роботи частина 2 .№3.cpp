#include <iostream>
#include <fstream>
#include <cstring> // Для роботи з масивами символів (strcpy, strcmp тощо)

class Military {
private:
    int serviceTerm; // Термін служби
    static int count; // Статичне поле для обліку кількості екземплярів

protected:
    char rank[50]; // Звання (максимум 50 символів)

public:
    char name[50]; // Ім'я (максимум 50 символів)

    // Конструктори
    Military() : serviceTerm(0) {
        strcpy(name, "Unknown");
        strcpy(rank, "Private");
        count++;
    }

    Military(const char* n, int st, const char* r) : serviceTerm(st) {
        strncpy(name, n, 49);
        name[49] = '\0'; // Забезпечення завершення рядка
        strncpy(rank, r, 49);
        rank[49] = '\0'; // Забезпечення завершення рядка
        count++;
    }

    Military(const Military& other) : serviceTerm(other.serviceTerm) {
        strncpy(name, other.name, 49);
        name[49] = '\0';
        strncpy(rank, other.rank, 49);
        rank[49] = '\0';
        count++;
    }

    // Деструктор
    ~Military() {
        count--;
    }

    // Методи-аксесори
    void setServiceTerm(int st) {
        serviceTerm = st;
    }

    int getServiceTerm() const {
        return serviceTerm;
    }

    void setRank(const char* r) {
        strncpy(rank, r, 49);
        rank[49] = '\0';
    }

    const char* getRank() const {
        return rank;
    }

    // Перевантажений метод для місця служби
    const char* serviceLocation(const char* branch) const {
        if (strcmp(branch, "Army") == 0  strcmp(branch, "Navy") == 0  strcmp(branch, "Air Force") == 0) {
            return branch;
        }
        return "";
    }

    int serviceLocation(const char* branch, int unitNumber) const {
        if ((strcmp(branch, "Army") == 0 && unitNumber == 101) ||
            (strcmp(branch, "Navy") == 0 && unitNumber == 202) ||
            (strcmp(branch, "Air Force") == 0 && unitNumber == 303)) {
            return unitNumber;
        }
        return 0;
    }

    void serviceLocation(const char* branch, int unitNumber, bool set) {
        if (set) {
            std::cout << "New service location set: " << branch << ", Unit " << unitNumber << std::endl;
        }
    }

    // Метод виводу на екран
    void display() const {
        std::cout << "Name: " << name << ", Service Term: " << serviceTerm << " years, Rank: " << rank << std::endl;
    }

    // Консольний метод ініціалізації
    void initFromConsole() {
        std::cout << "Enter name: ";
        std::cin.getline(name, 50);
        std::cout << "Enter service term: ";
        std::cin >> serviceTerm;
        std::cin.ignore(); // Ігнорування залишкового символу нового рядка
        std::cout << "Enter rank: ";
        std::cin.getline(rank, 50);
    }

    // Файловий метод зберігання
    void saveToFile(const char* filename) const {
        std::ofstream file(filename);
        if (file.is_open()) {
            file << name << " " << serviceTerm << " " << rank;
            file.close();
        }
    }

    // Файловий метод ініціалізації
    void initFromFile(const char* filename) {
        std::ifstream file(filename);
        if (file.is_open()) {
            file >> name >> serviceTerm >> rank;
            file.close();
        }
    }

    // Статичний метод для отримання кількості екземплярів
    static int getCount() {
        return count;
    }
};

// Ініціалізація статичного поля
int Military::count = 0;

// Головна програма
int main() {
    // Демонстрація роботи класу
    Military soldier1; // Конструктор за замовчуванням
    soldier1.display();

    Military soldier2("John Doe", 5, "Sergeant"); // Конструктор з параметрами
    soldier2.display();

    Military soldier3 = soldier2; // Конструктор копіювання
    soldier3.display();

    // Демонстрація перевантажених методів
    const char* branch = soldier2.serviceLocation("Army");
    std::cout << "Service Branch: " << (branch[0] ? branch : "Invalid") << std::endl;

    int unitNumber = soldier2.serviceLocation("Navy", 202);
    std::cout << "Unit Number: " << unitNumber << std::endl;

        soldier2.serviceLocation("Air Force", 303, true);

    // Демонстрація роботи з файлами
    soldier2.saveToFile("soldier2.txt");

    Military soldier4;
    soldier4.initFromFile("soldier2.txt");
    soldier4.display();

    // Демонстрація статичного поля
    std::cout << "Number of Military instances: " << Military::getCount() << std::endl;

    return 0;
}