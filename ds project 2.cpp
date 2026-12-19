#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class SuffixTreeNode
{
public:
    unordered_map<char, SuffixTreeNode*> children;
    vector<int> indexes;
};

class SuffixTree
{
private:
    SuffixTreeNode* root;

    void insertSuffix(const string& suffix, int index)
    {
        SuffixTreeNode* current = root;

        for (char c : suffix)
        {
            if (current->children.find(c) == current->children.end())
            {
                current->children[c] = new SuffixTreeNode();
            }

            current = current->children[c];
            current->indexes.push_back(index);
        }
    }

public:
    SuffixTree()
    {
        root = new SuffixTreeNode();
    }

    void buildTree(const string& text)
    {
        root = new SuffixTreeNode();

        for (int i = 0; i < text.length(); i++)
        {
            insertSuffix(text.substr(i), i);
        }
    }

    vector<int> search(const string& pattern)
    {
        SuffixTreeNode* current = root;

        for (char c : pattern)
        {
            if (current->children.find(c) == current->children.end())
            {
                return {};
            }

            current = current->children[c];
        }

        return current->indexes;
    }
};

class TextEditor
{
private:
    string text;
    string currentFile;
    SuffixTree tree;

public:

    void addText()
    {
        string filename;
        string input;

        cout << "Enter file name: ";
        getline(cin, filename);

        currentFile = filename;

        cout << "Enter text:\n";
        getline(cin, input);

        ofstream outFile(filename);

        if (!outFile)
        {
            cout << "Cannot create file.\n";
            return;
        }

        outFile << input;
        outFile.close();

        cout << "File saved successfully.\n";

        ifstream inFile(filename);

        if (!inFile)
        {
            cout << "Cannot load file.\n";
            return;
        }

        text = "";

        string line;

        while (getline(inFile, line))
        {
            text += line + "\n";
        }

        inFile.close();

        tree.buildTree(text);

        cout << "Text loaded into editor and suffix tree created.\n";
    }

    void loadFile()
    {
        string filename;

        cout << "Enter file name: ";
        getline(cin, filename);

        currentFile = filename;

        ifstream file(filename);

        if (!file)
        {
            cout << "Cannot open file.\n";
            return;
        }

        text = "";

        string line;

        while (getline(file, line))
        {
            text += line + "\n";
        }

        file.close();

        tree.buildTree(text);

        cout << "\nFile loaded successfully.\n";

        cout << "\n----- FILE CONTENT -----\n";
        cout << text;
        cout << "------------------------\n";
    }

    void editFile()
    {
        if (currentFile.empty())
        {
            cout << "No file loaded.\n";
            return;
        }

        cout << "\nCurrent file contents:\n";
        cout << text << endl;

        string newText;

        cout << "\nEnter text to add:\n";
        getline(cin, newText);

        ofstream file(currentFile, ios::app);

        if (!file)
        {
            cout << "Cannot open file.\n";
            return;
        }

        file << "\n" << newText;
        file.close();

        ifstream inFile(currentFile);

        text = "";

        string line;

        while (getline(inFile, line))
        {
            text += line + "\n";
        }

        inFile.close();

        tree.buildTree(text);

        cout << "\nFile updated successfully.\n";

        cout << "\n----- UPDATED CONTENT -----\n";
        cout << text;
        cout << "---------------------------\n";
    }

    void searchWord()
    {
        string word;

        cout << "Enter word: ";
        getline(cin, word);

        vector<int> result = tree.search(word);

        if (result.empty())
        {
            cout << "Word not found.\n";
            return;
        }

        cout << "Word found at positions:\n";

        for (int pos : result)
        {
            cout << pos << " ";
        }

        cout << endl;
    }

    void displayText()
    {
        cout << "\n----- TEXT CONTENT -----\n";
        cout << text;
        cout << "------------------------\n";
    }
};

int main()
{
    TextEditor editor;
    int choice;

    do
    {
        cout << "\n===== TEXT EDITOR =====\n";
        cout << "1. Add Text\n";
        cout << "2. Load Text File\n";
        cout << "3. Edit File\n";
        cout << "4. Search Word\n";
        cout << "5. Display Text\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            editor.addText();
            break;

        case 2:
            editor.loadFile();
            break;

        case 3:
            editor.editFile();
            break;

        case 4:
            editor.searchWord();
            break;

        case 5:
            editor.displayText();
            break;

        case 6:
            cout << "Goodbye.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}