#include <iostream>
#include <string>


class SortieAudio {
public:
    
    virtual void ouvrir() = 0;
    virtual void jouer(const std::string& son) = 0;
    virtual void fermer() = 0;
    
    
    virtual ~SortieAudio() {}
};


class HautParleur : public SortieAudio {
public:
    void ouvrir() override {
        std::cout << "Ouverture du haut-parleur." << std::endl;
    }
    
    void jouer(const std::string& son) override {
        std::cout << "Jouer '" << son << "' via le haut-parleur." << std::endl;
    }
    
    void fermer() override {
        std::cout << "Fermeture du haut-parleur." << std::endl;
    }
};


class CasqueBT : public SortieAudio {
public:
    void ouvrir() override {
        std::cout << "Ouverture du casque Bluetooth." << std::endl;
    }
    
    void jouer(const std::string& son) override {
        std::cout << "Jouer '" << son << "' via le casque Bluetooth." << std::endl;
    }
    
    void fermer() override {
        std::cout << "Fermeture du casque Bluetooth." << std::endl;
    }
};


class SortieHDMI : public SortieAudio {
public:
    void ouvrir() override {
        std::cout << "Ouverture de la sortie HDMI." << std::endl;
    }
    
    void jouer(const std::string& son) override {
        std::cout << "Jouer '" << son << "' via la sortie HDMI." << std::endl;
    }
    
    void fermer() override {
        std::cout << "Fermeture de la sortie HDMI." << std::endl;
    }
};


void tester(SortieAudio* sortie) {
    sortie->ouvrir();
    sortie->jouer("son de test");
    sortie->fermer();
}

int main() {
    
    SortieAudio* tab[3];
    
    tab[0] = new HautParleur();
    tab[1] = new CasqueBT();
    tab[2] = new SortieHDMI();
    
    for (int i = 0; i < 3; ++i) {
        std::cout << "Test du peripherique " << i + 1 << " :" << std::endl;
        tester(tab[i]);
        std::cout << std::endl;
    }
  
    return 0;
}
