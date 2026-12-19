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
            insertSuffix(text.substr(i), static_cast<int>(i));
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