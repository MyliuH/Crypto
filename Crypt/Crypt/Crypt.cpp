#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <locale>
#include <algorithm>
#include <windows.h>

using namespace std;



vector<vector<char>> make_cipher_table(string temp_keyword) {
    string alphabet = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    string keyword = "";
    for (int i = 0; i < temp_keyword.length(); i++) {
        for (int j = 0; j < alphabet.length(); j++) {
            char upword = toupper(temp_keyword[i]);
            if (upword == alphabet[j]) {
                keyword += alphabet[j];
                break;
            }
        }
    }

    set<char> used;
    vector<char> key_row;

    for (char c : keyword) {
        if (used.find(c) == used.end()) {
            used.insert(c);
            key_row.push_back(c);
        }
    }

    std::vector<char> rest;

    for (char c : alphabet) {
        if (std::find(key_row.begin(), key_row.end(), c) == key_row.end()) {
            rest.push_back(c);
        }
    }
    //for (char c : rest) {
    //    std::cout << c << " ";
    //}
    //cout << "\n";
    ////for (int i = 0; i < key_row.size(); i++) {
    ////    cout << i << " " << key_row[i] << "\n";
    ////}
    //
    vector<vector<char>> table;
    table.push_back(key_row);
    const size_t chunksize = 10;
    for (size_t i = 0; i < rest.size(); i += chunksize) {
        size_t end = min(i + 10, rest.size());
        vector<char> row(rest.begin() + i, rest.begin() + end);
        table.push_back(row);
    }

    return table;
}

string encode(string message, string keyword) {
    string nums[10] = { "0","9","8","7","6","5","4","3","2","1" };

    vector<vector<char>> table = make_cipher_table(keyword);
    string coded = "";
    for (char c : message) {
        bool found = false;
        c = toupper(c);
        for (int i = 0; i < table[0].size(); i++) {
            if (c == table[0][i]) {
                coded += nums[i];
                found = true;
                break;
            }
        }
        if (found) continue;

        for (int s = 1; s < table.size(); s++) {
            for (int i = 0; i < table[s].size(); i++) {
                if (c == table[s][i]) {
                    coded += to_string(s) + nums[i];
                    found = true;
                    break;
                }
            }
            if (found) break;
        }
        if (!found) {
            std::cout << "ERROR \n";
        }
    }

    return coded;
}

string decode(const string code, string keyword) {

    vector<char> nums = { '0','9','8','7','6','5','4','3','2','1' };

    vector<vector<char>> table = make_cipher_table(keyword);
    string result;
    for (int i = 0; i < code.length(); i++) {
        char c = code[i];
        int s = c - '0';
        if ((s == 1 ) or (s == 2) or (s == 3)) {
            
            auto it = find(nums.begin(), nums.end(), code[i + 1]);
            if (it != nums.end()) {
                size_t y = distance(nums.begin(), it);
                result += table[s][y];
                i += 1;
                continue;
            }
        }
        else {
            auto it = find(nums.begin(), nums.end(), code[i]);
            size_t y = distance(nums.begin(), it);
            result += table[0][y];
        }

    }
    return result;
}

int main()
{
    string keyword = "ДЯДИНА";
    string keyword2 = "аЛексЕй";
    setlocale(LC_ALL, "rus");
    vector<vector<char>> table = make_cipher_table(keyword);
    for (vector<char> c : table) {
        for (char j : c) {
            /*std::cout << j << " ";*/
        }
        /*cout << "\n";*/
    }
    SetConsoleCP(1251);       // для ввода
    SetConsoleOutputCP(1251); // для вывода
    cout << encode("аБраМов", keyword) << "\n";
    cout << decode(encode("АбРаМов", keyword), keyword) << "\n";
    /*cout << encode("Дмитрий",keyword) << "\n";*/
    while (true) {
        int val;
        string keyword, code;
        cout << "1) Расшифровка\n" << "2) Зашифровка\n" << "Выберите: ";
        cin >> val;
        cout << "Введите ключевое слово: ";
        cin >> keyword;
        if (val == 1) {
            cout << "Введите зашифрованный текст: ";
            cin >> code;
            cout << "Ваш разшифрованный текст: " << decode(code, keyword) << '\n';
        }
        else if (val == 2) {
            cout << "Введите текст, который хотите зашифровать: ";
            cin >> code;
            cout << "Ваш зашифрованный текст: " << encode(code,keyword) << '\n';
        }
    }
    
}


