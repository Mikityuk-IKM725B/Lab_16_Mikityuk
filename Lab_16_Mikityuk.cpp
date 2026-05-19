#include <iostream>
#include "windows.h"
using namespace std;
class Word
{
    string word;
    int pages[10];
    int page_count;

public:
    string get_word()
    {
        return word;
    }
    int get_page_count()
    {
        return page_count;
    }
    int get_page_at(int index)
    {
        if (index >= 0 && index < page_count)
        {
            return pages[index];
        }
        return 0;
    }
    void set_word(string wrd)
    {
        word = wrd;
    }
    void set_pages(int count)
    {
        if (count > 10) count = 10;
        if (count < 1) count = 1;
        page_count = count;
        for (int i = 0; i < page_count; i++)
        {
            cout << "Введіть номер сторінки #" << i + 1 << ": ";
            cin >> pages[i];
        }
    }
    void show()
    {
        cout << "Слово: \"" << word << "\" зустрічається на " << page_count << " сторінках, їх номери: ";
        for (int i = 0; i < page_count; i++) {
            cout << pages[i] << (i == page_count - 1 ? "" : ", ");
        }
        cout << endl;
    }
};
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int N;
    cout << "Введіть кількість слів: ";
    cin >> N;
    Word* words = new Word[N];
    for (int i = 0; i < N; i++)
    {
        string input_word;
        int count;

        cout << "\n Введення даних для слова : " << i + 1 << endl;
        cout << "Введіть слово: ";
        cin >> input_word;
        words[i].set_word(input_word);

        cout << "Введіть кількість сторінок для цього слова, від 1 до 10: ";
        cin >> count;
        words[i].set_pages(count);
    }
    cout << "\n_________________________________________" << endl;
    cout << "Повний список введених слів:" << endl;
    for (int i = 0; i < N; i++)
    {
        words[i].show();
    }
    cout << "___________________________________________" << endl;
    int limit;
    cout << "\nВведіть ліміт кількості сторінок: ";
    cin >> limit;
    cout << "\nА) Слова які зустрічаються більш ніж на " << limit << " сторінках:" << endl;
    bool found_a = false;
    for (int i = 0; i < N; i++)
    {
        if (words[i].get_page_count() > limit)
        {
            words[i].show();
            found_a = true;
        }
    }
    if (!found_a) cout << "Таких слів не знайдено." << endl;
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            if (words[j].get_word() > words[j + 1].get_word())
            {
                Word temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
    cout << "\nБ) Слова в алфавітному порядку:" << endl;
    for (int i = 0; i < N; i++)
    {
        words[i].show();
    }
    string search_word;
    cout << "\nВведіть слово для пошуку його сторінок: ";
    cin >> search_word;
    cout << "\nВ) Номери сторінок для слова \"" << search_word << "\":" << endl;
    bool found_s = false;
    for (int i = 0; i < N; i++)
    {
        if (words[i].get_word() == search_word)
        {
            cout << "Знайдене слово, його номери сторінок: ";
            for (int j = 0; j < words[i].get_page_count(); j++) 
            {
                cout << words[i].get_page_at(j) << (j == words[i].get_page_count() - 1 ? "" : ", ");
            }
            cout << endl;
            found_s = true;
            break;
        }
    }
    if (!found_s) cout << "Такого слова немає в базі." << endl;
    delete[] words;
    return 0;
}