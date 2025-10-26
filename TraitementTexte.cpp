#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

class Plugin {
public:
    virtual string nom() const = 0;
    virtual string traiter(const string& texte) = 0;
    virtual ~Plugin() {}
    static Plugin* creerPlugin(const string& type);
};

class Correcteur : public Plugin {
public:
    string nom() const override { return "Correcteur"; }
    string traiter(const string& texte) override {
        string t = texte;
        if (t.find("jsuis") != string::npos) t.replace(t.find("jsuis"), 5, "je suis");
        return t;
    }
};

class Traducteur : public Plugin {
public:
    string nom() const override { return "Traducteur"; }
    string traiter(const string& texte) override {
        string t = texte;
        if (t.find("bonjour") != string::npos) t.replace(t.find("bonjour"), 7, "hello");
        return t;
    }
};

class Analyseur : public Plugin {
public:
    string nom() const override { return "Analyseur"; }
    string traiter(const string& texte) override {
        if (texte.size() > 40) return texte + "\nPhrase longue";
        return texte;
    }
};

Plugin* Plugin::creerPlugin(const string& type) {
    if (type == "correcteur") return new Correcteur();
    if (type == "traducteur") return new Traducteur();
    if (type == "analyseur") return new Analyseur();
    return nullptr;
}

int main() {
    vector<Plugin*> plugins;
    plugins.push_back(Plugin::creerPlugin("correcteur"));
    plugins.push_back(Plugin::creerPlugin("traducteur"));
    plugins.push_back(Plugin::creerPlugin("analyseur"));

    string texte;
    cout << "Texte : ";
    getline(cin, texte);

    for (auto p : plugins) {
        texte = p->traiter(texte);
        cout << "\n[" << p->nom() << "]\n" << texte << endl;
        delete p;
    }
    return 0;
}
