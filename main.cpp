#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
using namespace std;

// Базовый класс квартиры
class Apartment {
public:
    string address;
    int price, area, floor;
    Apartment(string a, int p, int s, int f) : address(a), price(p), area(s), floor(f) {
        if (a.empty() || p <= 0 || s <= 0 || f <= 0)
            throw out_of_range("Invalid apartment data");
    }
    virtual ~Apartment() = default;
    virtual int rooms() const = 0;
    void print() const {
        cout << address << " | Price: " << price << " | Area: " << area
             << " | Floor: " << floor << " | Rooms: " << rooms() << '\n';
    }
};
class OneRoom : public Apartment {
public:
    using Apartment::Apartment;
    int rooms() const override { return 1; }
};
class TwoRoom : public Apartment {
public:
    using Apartment::Apartment;
    int rooms() const override { return 2; }
};
class ThreeRoom : public Apartment {
public:
    using Apartment::Apartment;
    int rooms() const override { return 3; }
};

// Фабрика объектов
unique_ptr<Apartment> createApartment(int r, string a, int p, int s, int f) {
    if (r == 1) return make_unique<OneRoom>(a,p,s,f);
    if (r == 2) return make_unique<TwoRoom>(a,p,s,f);
    if (r == 3) return make_unique<ThreeRoom>(a,p,s,f);
    throw out_of_range("Invalid room count");
}

string readText(const string& prompt) {
    cout << prompt;
    string text;
    if (!getline(cin,text)) throw runtime_error("Input closed");
    return text;
}

// Проверка числа и диапазона с повторным запросом
int readInt(const string& prompt, int low, int high) {
    while (true) {
        string text = readText(prompt);
        try {
            istringstream in(text);
            long long n;
            char extra;
            if (!(in >> n) || (in >> extra)) throw invalid_argument("Enter an integer");
            if (n < low || n > high) throw out_of_range("Number out of range");
            return static_cast<int>(n);
        } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
    }
}

class Catalog {
    vector<unique_ptr<Apartment>> items;
public:
    void add() {
        int r = readInt("Rooms (1-3): ",1,3);
        string a = readText("Address: ");
        int p = readInt("Price: ",1,2147483647);
        int s = readInt("Area (m2): ",1,100000);
        int f = readInt("Floor: ",1,1000);
        items.push_back(createApartment(r,a,p,s,f));
        cout << "Added\n";
    }
    void check() const {
        if (items.empty()) throw logic_error("Catalog is empty");
    }
    void show() const {
        check();
        for (size_t i=0; i<items.size(); ++i) {
            cout << i+1 << ". "; items[i]->print();
        }
    }
    void remove() {
        check();
        int i = readInt("Apartment number: ",1,2147483647);
        if (static_cast<size_t>(i)>items.size()) throw out_of_range("Apartment not found");
        items.erase(items.begin()+i-1);
        cout << "Removed\n";
    }
    // Сортировка по выбранному критерию
    void sortItems() {
        check();
        int c = readInt("1. Price 2. Area 3. Floor: ",1,3);
        sort(items.begin(),items.end(),[c](const auto& a,const auto& b) {
            if (c==1) return a->price < b->price;
            if (c==2) return a->area < b->area;
            return a->floor < b->floor;
        });
        show();
    }
    // Линейный поиск по адресу, цене или комнатам
    void search() const {
        check();
        int c = readInt("1. Address 2. Max price 3. Rooms: ",1,3);
        string a;
        int n=0;
        if (c==1) a=readText("Address or part of it: ");
        else n=readInt("Value: ",1,c==3?3:2147483647);
        bool found=false;
        for (const auto& x:items) {
            if ((c==1 && x->address.find(a)!=string::npos) ||
                (c==2 && x->price<=n) || (c==3 && x->rooms()==n)) {
                x->print(); found=true;
            }
        }
        if (!found) cout << "No matches\n";
    }
    // Сохранение типа и полей каждого объекта
    void save(const string& filename) const {
        ofstream out(filename);
        if (!out) throw runtime_error("Cannot open file for writing");
        for (const auto& x:items)
            out << x->rooms() << ' ' << quoted(x->address) << ' ' << x->price
                << ' ' << x->area << ' ' << x->floor << '\n';
        out.close();
        if (!out) throw runtime_error("Write failed");
        cout << "Saved\n";
    }
    // Загрузка во временный контейнер защищает старые данные при ошибке
    void load(const string& filename) {
        ifstream in(filename);
        if (!in) throw runtime_error("Cannot open file for reading");
        vector<unique_ptr<Apartment>> temp;
        string line;
        while (getline(in,line)) {
            istringstream row(line);
            int r,p,s,f; string a; char extra;
            if (!(row >> r >> quoted(a) >> p >> s >> f) || (row >> extra))
                throw runtime_error("Invalid file format");
            temp.push_back(createApartment(r,a,p,s,f));
        }
        if (in.bad() || !in.eof()) throw runtime_error("Read failed");
        items=move(temp);
        cout << "Loaded: " << items.size() << '\n';
    }
};

int main() {
    Catalog catalog;
    while (cin) {
        cout << "\n1. Add\n2. Show\n3. Remove\n4. Sort\n5. Search\n6. Save\n7. Load\n0. Exit\n";
        try {
            int c=readInt("Choice: ",0,7);
            switch(c) {
                case 0: return 0;
                case 1: catalog.add(); break;
                case 2: catalog.show(); break;
                case 3: catalog.remove(); break;
                case 4: catalog.sortItems(); break;
                case 5: catalog.search(); break;
                case 6: {
                    string file=readText("Filename: ");
                    try { catalog.save(file); }
                    catch (const runtime_error& e) {
                        cout << "Error: " << e.what() << '\n';
                        catalog.save(readText("Try another filename: "));
                    }
                    break;
                }
                case 7: catalog.load(readText("Filename: ")); break;
            }
        } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
    }
}
