#include <iostream>
#include <string>
#include <memory>
#include <utility>

using namespace std;

// Абстрактный класс стратегии шифрования
class Encryption {
    static int count;
public:
    Encryption() { ++count; }
    Encryption(const Encryption&) { ++count; }
    virtual ~Encryption() { --count; }
    static int getCount() { return count; }
    virtual string encrypt(const string& text) const = 0;
    virtual string decrypt(const string& text) const = 0;
    virtual unique_ptr<Encryption> clone() const = 0;
};

int Encryption::count = 0;

// Шифр Цезаря
class Caesar : public Encryption {
    int shift;
public:
    Caesar(int key) : shift((key % 26 + 26) % 26) {}
    string encrypt(const string& text) const override {
        string result = text;
        for (char& c : result) {
            if (c >= 'A' && c <= 'Z') c = 'A' + (c - 'A' + shift) % 26;
            else if (c >= 'a' && c <= 'z') c = 'a' + (c - 'a' + shift) % 26;
        }
        return result;
    }
    string decrypt(const string& text) const override {
        string result = text;
        for (char& c : result) {
            if (c >= 'A' && c <= 'Z') c = 'A' + (c - 'A' + 26 - shift) % 26;
            else if (c >= 'a' && c <= 'z') c = 'a' + (c - 'a' + 26 - shift) % 26;
        }
        return result;
    }
    unique_ptr<Encryption> clone() const override {
        return make_unique<Caesar>(*this);
    }
};

// Шифрование XOR
class XorCipher : public Encryption {
    unsigned char key;
public:
    XorCipher(unsigned char k) : key(k) {}
    string encrypt(const string& text) const override {
        string result = text;
        for (char& c : result) c = static_cast<char>(static_cast<unsigned char>(c) ^ key);
        return result;
    }
    string decrypt(const string& text) const override {
        return encrypt(text);
    }
    unique_ptr<Encryption> clone() const override {
        return make_unique<XorCipher>(*this);
    }
};

// Фабрика объектов
unique_ptr<Encryption> createEncryption(int type, int key) {
    if (type == 1) return make_unique<Caesar>(key);
    if (type == 2) return make_unique<XorCipher>(key);
    return nullptr;
}

// Контекст паттерна Стратегия
class Encryptor {
    unique_ptr<Encryption> strategy;
public:
    void setStrategy(unique_ptr<Encryption> s) {
        strategy = move(s);
    }
    string encrypt(const string& text) const { return strategy->encrypt(text); }
    string decrypt(const string& text) const { return strategy->decrypt(text); }
};

int main() {
    string text = "Hello World";
    Encryptor context;
    cout << "Original: " << text << '\n';
    {
        auto caesar = createEncryption(1, 3);
        auto copy = caesar->clone();
        context.setStrategy(move(caesar));
        string encrypted = context.encrypt(text);
        cout << "Caesar: " << encrypted << '\n';
        cout << "Decrypted: " << context.decrypt(encrypted) << '\n';
        cout << "Clone: " << copy->encrypt(text) << '\n';
        cout << "Active objects: " << Encryption::getCount() << '\n';
        context.setStrategy(createEncryption(2, 42));
        encrypted = context.encrypt(text);
        // Байты XOR выводятся числами, чтобы избежать управляющих символов
        cout << "XOR bytes: ";
        for (unsigned char c : encrypted) cout << static_cast<int>(c) << ' ';
        cout << "\nDecrypted: " << context.decrypt(encrypted) << '\n';
    }
    cout << "Active objects: " << Encryption::getCount() << '\n';
    return 0;
}
