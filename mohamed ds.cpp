class Editor
{
private:
string filename, content;
SuffixTree tree;

void load(const string& file)
{
ifstream in(file);
if (!in) { cout << "Cannot open file.\\n"; return; }

filename = file;
content.clear();

string line;
while (getline(in, line)) content += line + "\\n";

tree.build(content);
}
};
