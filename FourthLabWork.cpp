/*
1) С клавиатуры или с файла (*) (пользователь сам может выбрать способ ввода) вводится последовательность, содержащая от 1 до 50 слов, в каждом из которых от 1 до 10 строчных латинских букв и цифр. Между соседними словами произвольное количество пробелов. За последним символом стоит точка.

2) Необходимо отредактировать входной текст:
·удалить лишние пробелы;
·удалить лишние знаки препинания (под «лишними» подразумевается несколько подряд идущих знаков (обратите внимание, что «…» - корректное использование
знака) в тексте);
·исправить регистр букв, если это требуется (пример некорректного использования регистра букв: пРиМЕр);
3) Вывести на экран только те слова последовательности, в которых встречаются одинаковые буквы.
4) Вывести на экран количество символов в каждом слове исходной последовательности.
5) Необходимо найти все подстроки, которую введёт пользователь в имеющейся строке. Реализуйте два алгоритма: первый алгоритма – Линейный поиск,
а второй алгоритм согласно вашему номеру в списке. Четные номера должны реализовать алгоритм КМП, а нечетные – Бойера-Мура. (*)*/
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cctype>
#include <algorithm>



using namespace std;



const int MAX_WORDS = 50;
const int MAX_WORD_LEN = 10;

struct WordInfo {
    char word[MAX_WORD_LEN + 1];
    int length;
};



void inputText(string& text) {
    setlocale(LC_ALL, "rus");
    string choice;
    cout << "Выберите способ ввода (1 - с клавиатуры, 2 - из файла): ";
    getline(cin, choice);

    if (choice == "1") {
        cout << "Введите текст (последний символ обязательно должен быть точкой): ";
        getline(cin, text, '.');
        text += '.';
    }
    else if (choice == "2") {
        string filename;
        cout << "Введите имя файла: ";
        getline(cin, filename);
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Ошибка открытия файла!" << endl;
            exit(1);
        }
        getline(file, text, '.');
        text += '.';
        file.close();
    }
    else {
        cerr << "Неверный выбор!" << endl;
        exit(1);
    }
}

string cleanText(const string& input) {
    string result;
    bool lastWasPunct = false;
    bool lastWasSpace = false;
    bool firstChar = true;

    for (size_t i = 0; i < input.length(); i++) {
        char c = input[i];

        if (isspace(c)) {
            if (!lastWasSpace && !result.empty() && i + 1 < input.length()) {
                result += ' ';
                lastWasSpace = true;
            }
            continue;
        }
        lastWasSpace = false;

        if (ispunct(c) && c != '.') {
            if (!lastWasPunct) {
                result += c;
            }
            lastWasPunct = true;
            continue;
        }

        if (c == '.' && i + 2 < input.length() && input[i + 1] == '.' && input[i + 2] == '.') {
            if (!lastWasPunct) {
                result += "...";
                i += 2;
            }
            lastWasPunct = true;
            continue;
        }

        lastWasPunct = false;

        if (firstChar && isalpha(c)) {
            result += toupper(c);
            firstChar = false;
        }
        else {
            result += tolower(c);
        }
    }

    if (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }
    return result;
}

int splitIntoWords(const string& text, WordInfo words[]) {
    int wordCount = 0;
    int pos = 0;
    int len = text.length();

    while (pos < len && wordCount < MAX_WORDS) {
        while (pos < len && !isalnum(text[pos])) {
            pos++;
        }
        if (pos >= len) break;
        int start = pos;
        int wordLen = 0;
        while (pos < len && isalnum(text[pos]) && wordLen < MAX_WORD_LEN) {
            wordLen++;
            pos++;
        }
        strncpy_s(words[wordCount].word, text.c_str() + start, wordLen);
        words[wordCount].word[wordLen] = '\0';
        words[wordCount].length = wordLen;
        wordCount++;
    }

    return wordCount;
}

bool hasDuplicateLetters(const char* word) {
    bool letters[256] = { false };
    for (int i = 0; word[i] != '\0'; i++) {
        if (isalpha(word[i])) {
            char lowerC = tolower(word[i]);
            if (letters[(int)lowerC]) {
                return true;
            }
            letters[(int)lowerC] = true;
        }
    }
    return false;
}

void linearSearch(const string& text, const string& pattern, int positions[], int& count) {
    count = 0;
    int n = text.length();
    int m = pattern.length();
    if (m == 0) return;

    for (int i = 0; i <= n - m; i++) {
        bool found = true;
        for (int j = 0; j < m; j++) {
            if (text[i + j] != pattern[j]) {
                found = false;
                break;
            }
        }
        if (found) {
            positions[count] = i;
            count++;
        }
    }
}

void kmpSearch(const string& text, const string& pattern, int positions[], int& count) {
    count = 0;
    int n = text.length();
    int m = pattern.length();
    if (m == 0) return;

    int lps[MAX_WORD_LEN * 5];
    lps[0] = 0;
    int len = 0;
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                i++;
            }
        }
    }

    i = 0;
    int j = 0;
    while (i < n) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }
        if (j == m) {
            positions[count] = i - j;
            count++;
            j = lps[j - 1];
        }
        else if (i < n && pattern[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            }
            else {
                i++;
            }
        }
    }
}

#define ALPHABET 256
void boyerMooreSearch(const string& text, const string& pattern, int positions[], int& count) {
    count = 0;
    int n = text.length();
    int m = pattern.length();
    if (m == 0) return;

    int badChar[ALPHABET];
    for (int i = 0; i < ALPHABET; i++) {
        badChar[i] = -1;
    }
    for (int i = 0; i < m; i++) {
        badChar[(int)pattern[i]] = i;
    }

    int shift = 0;
    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[shift + j]) {
            j--;
        }
        if (j < 0) {
            positions[count] = shift;
            count++;
            shift += (shift + m < n) ? m - badChar[text[shift + m]] : 1;
        }
        else {
            shift += max(1, j - badChar[text[shift + j]]);
        }
    }
}

int main() {
    string originalText, cleanedText;
    WordInfo words[MAX_WORDS];
    int wordCount;

    inputText(originalText);
    cout << "\nИсходный текст: " << originalText << endl;

    cleanedText = cleanText(originalText);
    cout << "Очищенный текст: " << cleanedText << endl;

    wordCount = splitIntoWords(cleanedText, words);

    cout << "\nСлова с одинаковыми буквами:" << endl;
    for (int i = 0; i < wordCount; i++) {
        if (hasDuplicateLetters(words[i].word)) {
            cout << words[i].word << " ";
        }
    }
    cout << endl;

    cout << "\nКоличество символов в каждом слове:" << endl;
    for (int i = 0; i < wordCount; i++) {
        cout << words[i].word << ": " << words[i].length << endl;
    }

    cout << "\nВведите подстроку для поиска: ";
    string substring;
    getline(cin, substring);

    int positions[100];
    int posCount;

    linearSearch(cleanedText, substring, positions, posCount);
    cout << "Линейный поиск: ";
    if (posCount == 0) {
        cout << "не найдено";
    }
    else {
        for (int i = 0; i < posCount; i++) {
            cout << positions[i] << " ";
        }
    }
    cout << endl;

    cout << "Выберите алгоритм для второго поиска (1 - КМП, 2 - Бойер-Мур): ";
    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        kmpSearch(cleanedText, substring, positions, posCount);
        cout << "Алгоритм КМП: ";
    }
    else {
        boyerMooreSearch(cleanedText, substring, positions, posCount);
        cout << "Алгоритм Бойера-Мура: ";
    }

    if (posCount == 0) {
        cout << "не найдено";
    }
    else {
        for (int i = 0; i < posCount; i++) {
            cout << positions[i] << " ";
        }
    }
    cout << endl;

    return 0;
}