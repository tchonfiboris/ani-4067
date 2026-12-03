#include <iostream>
#include <vector>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long mono = 0;
    long long stereo = 0;
    std::vector<std::string> doublent;

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long cout_tache;
        char p;
        std::cin >> nom >> cout_tache >> p;

        mono += cout_tache;
        if (p == 'V') {
            stereo += 2 * cout_tache;
            doublent.push_back(nom);
        } else {
            stereo += cout_tache;
        }
    }

    long long naif = 2 * mono;
    long long economie = naif - stereo;

    std::cout << "MONO " << mono << std::endl;
    std::cout << "STEREO " << stereo << std::endl;

    if (mono == 0) {
        std::cout << "RAPPORT AUCUN" << std::endl;
    } else {
        long long rapport = (stereo * 100) / mono;
        std::cout << "RAPPORT " << rapport << std::endl;
    }

    std::cout << "NAIF " << naif << std::endl;
    std::cout << "ECONOMIE " << economie << std::endl;

    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : doublent) {
            std::cout << " " << nom;
        }
    }
    std::cout << std::endl;

    return 0;
}