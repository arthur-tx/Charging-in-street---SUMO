#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <libsumo/libsumo.h>

using namespace std;
using namespace libsumo;

int main() {
    Simulation::start({"sumo-gui", "-c", "simulacao/07_Eletrico/osm.sumocfg"});
    
    string edge_posto = "E0"; 
    string edge_saida = "115018787"; // ID da saída do posto rua a frente do posto criado
    
    vector<string> carros_iniciados;
    vector<string> carros_desviados;
    vector<string> carros_no_posto;
    vector<string> carros_concluidos;

    // config pra gerar bateria aleatoria (25% a 45%) na hora do spawn
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(25.0, 45.0);

    int passo = 0;
    
    while (Simulation::getMinExpectedNumber() > 0) {
        Simulation::step();
        vector<string> frota = Vehicle::getIDList();
        
        if (passo % 10 == 0) {
            for (string veiculo : frota) {
                try {
                    string rua_atual = Vehicle::getRoadID(veiculo);
                    string max_str = Vehicle::getParameter(veiculo, "device.battery.capacity");
                    
                    if (max_str.empty()) continue; // pula os não elétricos
                    double max = stod(max_str);

                    // sorteia a bateria inicial pra ninguem comecar full
                    if (find(carros_iniciados.begin(), carros_iniciados.end(), veiculo) == carros_iniciados.end()) {
                        double porcentagem_inicial = dist(gen);
                        double carga_inicial = (porcentagem_inicial / 100.0) * max;
                        
                        Vehicle::setParameter(veiculo, "device.battery.actualBatteryCapacity", to_string(carga_inicial));
                        carros_iniciados.push_back(veiculo);
                    }

                    // salva o carro quando ele chega no posto
                    if (find(carros_desviados.begin(), carros_desviados.end(), veiculo) != carros_desviados.end() &&
                        find(carros_no_posto.begin(), carros_no_posto.end(), veiculo) == carros_no_posto.end() &&
                        rua_atual == edge_posto) {
                        
                        carros_no_posto.push_back(veiculo);
                    }

                    // verifica se o carro terminou de carregar e ja saiu do posto
                    if (find(carros_no_posto.begin(), carros_no_posto.end(), veiculo) != carros_no_posto.end() &&
                        find(carros_concluidos.begin(), carros_concluidos.end(), veiculo) == carros_concluidos.end() &&
                        rua_atual != edge_posto) {
                        
                        // enche a bateria e muda a cor pra verde
                        Vehicle::setParameter(veiculo, "device.battery.actualBatteryCapacity", max_str);
                        Vehicle::setColor(veiculo, libsumo::TraCIColor(0, 255, 0, 255));
                        
                        cout << "[STATUS] Veiculo '" << veiculo << "' concluiu recarga (Bateria 100%) e retornou a rota." << endl;
                        carros_concluidos.push_back(veiculo);
                    }

                    // logica de desvio quando a bateria ta fraca
                    string atual_str = Vehicle::getParameter(veiculo, "device.battery.chargeLevel");
                    double atual = stod(atual_str);
                    double porcentagem = (atual / max) * 100.0;

                    if (porcentagem <= 30.0 && find(carros_desviados.begin(), carros_desviados.end(), veiculo) == carros_desviados.end()) {
                        carros_desviados.push_back(veiculo); // evita spam no console
                        
                        try {
                            // muda a rota pra passar no posto e ir pra saida
                            Vehicle::changeTarget(veiculo, edge_saida);
                            Vehicle::setVia(veiculo, vector<string>{edge_posto});
                            Vehicle::rerouteTraveltime(veiculo);
                            
                            // simula carregador de 100kW, com uma regra de 3 pra achar o tempo de recarga (simulando algo mais real)
                            double potencia_posto_w = 100000.0;
                            double energia_faltante_wh = max - atual;
                            double tempo_recarga = (energia_faltante_wh / potencia_posto_w) * 3600.0;
                            
                            // manda o carro parar no posto pelo tempo calculado
                            Vehicle::setStop(veiculo, edge_posto, 25.0, 0, tempo_recarga, 0);
                            
                            cout << "[AÇÃO] Bateria de '" << veiculo << "' em nível critico (" << porcentagem << "%). Desviando para o posto!" << endl;
                            Vehicle::setColor(veiculo, libsumo::TraCIColor(0, 0, 255, 255)); // fica azul qnd vai carregar
                        } catch (libsumo::TraCIException& erro) {
                            cout << "[ERRO] Falha ao tentar parar o veiculo '" << veiculo << "': " << erro.what() << endl;
                        }
                    }
                } catch (...) {}
            }
        }
        passo++;
    }

    Simulation::close();
    return 0;
}