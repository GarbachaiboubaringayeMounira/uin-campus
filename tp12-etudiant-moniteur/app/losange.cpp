// TP12, partie A : le losange (héritage multiple).
//   (aucune macro)              A.1 : héritage ordinaire, Personne construite deux fois
//   AFFICHER_NOM                A.2 : m.nom() est ambigu                  -> ERREUR de compilation
//   HERITAGE_VIRTUEL            A.3 : public virtual, sans corriger Moniteur -> ERREUR de compilation
//   HERITAGE_VIRTUEL + CORRIGE  A.4 : héritage virtuel corrigé            -> Personne construite une fois

#include <print>
#include <string>
#include <utility>

#ifdef HERITAGE_VIRTUEL
#define BASE_PERSONNE virtual
#else
#define BASE_PERSONNE
#endif

class Personne {
public:
    explicit Personne(std::string nom) : nom_{std::move(nom)}
    {
        std::println("  Personne({})", nom_);
    }
    [[nodiscard]] const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

class Etudiant : public BASE_PERSONNE Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)}
    {
        std::println("  Etudiant({})", matricule_);
    }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }

private:
    std::string matricule_;
};

class Employe : public BASE_PERSONNE Personne {
public:
    Employe(std::string nom, long long indemnite)
        : Personne{std::move(nom)}, indemnite_{indemnite}
    {
        std::println("  Employe({} F)", indemnite_);
    }
    [[nodiscard]] long long indemnite() const { return indemnite_; }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(const std::string& nom, std::string matricule, long long indemnite, std::string ue)
        : // Avec l'héritage virtuel, c'est Moniteur qui construit la base virtuelle.
#ifdef CORRIGE
          Personne{nom},
#endif
          Etudiant{nom, std::move(matricule)},
          Employe{nom, indemnite},
          ueEncadree_{std::move(ue)}
    {
        std::println("  Moniteur({})", ueEncadree_);
    }

private:
    std::string ueEncadree_;
};

int main()
{
    Moniteur m{"Garba", "UIN-2026-042", 45'000, "INF201"};
    std::println("sizeof(Moniteur) = {}", sizeof(Moniteur));
#ifdef AFFICHER_NOM
    std::println("{}", m.nom());
#endif
}
