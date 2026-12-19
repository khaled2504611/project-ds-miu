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