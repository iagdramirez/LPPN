#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <random>
#include <chrono>
#include <map>
#include <numeric>
#include <algorithm>

using namespace std;

// -----------------------------
// Estructura de datos
// -----------------------------
struct User {
    int id;
    int edad;
    string pais;
    int score;
};

// -----------------------------
// Variables globales protegidas
// -----------------------------
vector<User> results;
mutex results_mutex;

// -----------------------------
// Simulación de API
// -----------------------------
User fake_api_call(int user_id) {
    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<> delay(200, 800);
    uniform_int_distribution<> edad(18, 60);
    uniform_int_distribution<> score(40, 100);
    vector<string> paises = {"SV", "GT", "HN", "CR"};
    uniform_int_distribution<> pais_idx(0, paises.size() - 1);

    this_thread::sleep_for(chrono::milliseconds(delay(gen)));

    return {
        user_id,
        edad(gen),
        paises[pais_idx(gen)],
        score(gen)
    };
}

// -----------------------------
// Worker concurrente
// -----------------------------
void worker(int user_id) {
    User u = fake_api_call(user_id);
    lock_guard<mutex> lock(results_mutex);
    results.push_back(u);
}

int main() {
    cout << "🚀 Demo de poder en C++\n\n";

    auto start = chrono::high_resolution_clock::now();

    // -----------------------------
    // Concurrencia real (threads)
    // -----------------------------
    vector<thread> threads;
    for (int i = 1; i <= 20; i++) {
        threads.emplace_back(worker, i);
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "✔ Datos obtenidos en " << elapsed.count() << " segundos\n\n";

    // -----------------------------
    // Análisis de datos
    // -----------------------------
    vector<int> scores;
    map<string, int> pais_count;

    for (const auto& u : results) {
        scores.push_back(u.score);
        pais_count[u.pais]++;
    }

    double promedio = accumulate(scores.begin(), scores.end(), 0.0) / scores.size();
    int max_score = *max_element(scores.begin(), scores.end());
    int min_score = *min_element(scores.begin(), scores.end());

    cout << "📊 Estadísticas generales\n";
    cout << "- Usuarios procesados: " << results.size() << "\n";
    cout << "- Score promedio: " << promedio << "\n";
    cout << "- Score máximo: " << max_score << "\n";
    cout << "- Score mínimo: " << min_score << "\n\n";

    // -----------------------------
    // Agrupación
    // -----------------------------
    cout << "🌎 Usuarios por país:\n";
    for (const auto& [pais, total] : pais_count) {
        cout << "  " << pais << ": " << total << "\n";
    }

    // -----------------------------
    // Lógica de negocio
    // -----------------------------
    cout << "\n🤖 Evaluación automática:\n";
    for (const auto& u : results) {
        string estado = (u.score >= 70) ? "APROBADO" : "RECHAZADO";
        cout << "Usuario " << u.id
             << " | Score: " << u.score
             << " | " << estado << "\n";
    }

    cout << "\n💪 Demo completada con éxito\n";
    return 0;
}
