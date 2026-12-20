
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Node
{
    unordered_map<char, Node*> next;
    vector<int> pos;
};

class SuffixTree
{
private:
    Node* root = new Node();

    void insertSuffix(const string& s, int idx)
    {
        Node* cur = root;

        for (char c : s)
        {
            if (!cur->next[c]) cur->next[c] = new Node();

            cur = cur->next[c];
            cur->pos.push_back(idx);
        }
    }

public:
    void build(const string& text)
    {
        root = new Node();

        for (size_t i = 0; i < text.size(); i++)
        {
            insertSuffix(text.substr(i), static_cast<int>(i));
        }
    }

    vector<int> search(const string& pat)
    {
        Node* cur = root;

        for (char c : pat)
        {
            if (!cur->next[c]) return {};

            cur = cur->next[c];
        }

        return cur->pos;
    }
};

class Editor
{
private:
    string filename, content;
    SuffixTree tree;

    void load(const string& file)
    {
        ifstream in(file);
        if (!in) { cout << "Cannot open file.\n"; return; }

        filename = file;
        content.clear();

        string line;

        while (getline(in, line)) content += line + "\n";

        tree.build(content);
    }

public:
    void addFile()
    {
        string f, txt;
        cout << "File name: "; getline(cin, f);
        cout << "Text: "; getline(cin, txt);

        ofstream out(f);
        if (!out) { cout << "Cannot create file.\n"; return; }

        out << txt;
        out.close();
        load(f);
    }

    void showFile()
    {
        string f;
        cout << "File name: "; getline(cin, f);
        load(f);
        cout << "\n--- " << filename << " ---\n" << content;
    }

    void editFile()
    {
        string f, add;
        cout << "File name: "; getline(cin, f);
        load(f);

        cout << "Current:\n" << content << "Text to append: ";
        getline(cin, add);

        ofstream out(filename, ios::app);
        out << add << "\n";
        out.close();

        load(filename);
    }

    void searchText()
    {
        string q;
        cout << "Search word/phrase: "; getline(cin, q);

        auto res = tree.search(q);
        if (res.empty()) { cout << "Not found.\n"; return; }

        cout << "Found in " << filename << " at positions: ";
        for (int p : res) cout << p << " ";
        cout << "\n";
    }
};

int main()
{
    Editor ed;
    string choice;

    while (true)
    {
        cout << "\n1.Add  2.Show  3.Edit  4.Search  5.Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

		if (choice == "1") ed.addFile();
		else if (choice == "2") ed.showFile();
		else if (choice == "3") ed.editFile();
		else if (choice == "4") ed.searchText();
		else if (choice == "5") break;
		else if (choice != "1" || "2" || "3" || "4" || "5") cout << " Invalid Input";
    }

 
}
