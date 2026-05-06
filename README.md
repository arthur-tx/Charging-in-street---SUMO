# Simulação de Veículos Elétricos - Ouro Preto (07_Eletrico)

Este repositório contém a simulação interativa de veículos elétricos rodando na topologia da cidade de Ouro Preto, utilizando o Eclipse SUMO em conjunto com uma lógica de controle em C++.

## 📁 Estrutura do Projeto e Arquivos Importantes

O projeto está dividido entre a infraestrutura visual/simulação e o código-fonte ("cérebro") da lógica.

### 1. Código Fonte (`src/`)
* **`gestor_bateria.cpp`**: O cérebro do projeto escrito em C++. Utiliza a biblioteca TraCI para se comunicar com o SUMO em tempo real, gerenciar ativamente o nível de bateria dos veículos elétricos e orquestrar as ordens de recarga ou parada quando a bateria atinge níveis críticos.

### 2. Simulação e Malha Viária (`simulacao/`)
* **`osm.sumocfg`**: O arquivo de configuração principal que carrega a rede, as rotas e os arquivos adicionais para o SUMO executar.
* **`osm.net.xml`**: Representa a rede viária física (ruas, cruzamentos, semáforos) gerada a partir do mapa real de Ouro Preto.
* **`osm.rou.xml`**: Define as rotas e os veículos que vão trafegar na simulação.
* **`ev_config.add.xml`**: Contém as configurações físicas e elétricas da bateria do veículo (capacidade, taxa de consumo, etc).
* **`posto.add.xml`**: Define a infraestrutura do eletroposto (estação de carregamento) e sua localização na via.

*(Nota: O arquivo bruto `map.osm` foi ignorado no versionamento por ser muito pesado e não ser necessário para rodar a simulação pronta, assim como os executáveis compilados).*

## 🚀 Como Compilar e Executar

Para rodar esta simulação, você precisa ter o SUMO instalado e um compilador C++ (g++).

1. **Abra o terminal** e navegue até a pasta raiz deste repositório.
2. **Compile o código C++**:
   ```bash
   cd src
   g++ gestor_bateria.cpp -o gestor -ltraci -ltcpip
   cd ..
   ```
3. **Execute o gestor de bateria**:
   ```bash
   ./src/gestor
   ```
4. O código C++ iniciará automaticamente a interface do SUMO-GUI. Aumente o **Delay** e clique em **Play** para ver o gerenciamento da bateria em tempo real.
