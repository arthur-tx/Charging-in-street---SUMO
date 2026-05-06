# Simulação de Veículos Elétricos - Ouro Preto (07_Eletrico)

Este diretório contém a prova de conceito e simulação inicial de veículos elétricos rodando na topologia da cidade de Ouro Preto, utilizando o Eclipse SUMO.

## 📁 Arquivos Importantes

Estes são os códigos essenciais que compõem a simulação:

* **`osm.sumocfg`**: É o "coração" da simulação. Este é o arquivo de configuração principal que carrega a rede, as rotas e os arquivos adicionais para o SUMO executar tudo junto.
* **`osm.net.xml`**: Representa a rede viária física (ruas, cruzamentos, semáforos) gerada a partir do mapa real de Ouro Preto.
* **`osm.rou.xml`**: Define as rotas e os veículos que vão trafegar na simulação.
* **`ev_config.add.xml`**: Contém as configurações físicas e elétricas da bateria do veículo (capacidade, taxa de consumo, etc).
* **`posto.add.xml`**: Define a infraestrutura do eletroposto (estação de carregamento) e sua localização na via.

*(Nota: O arquivo bruto `map.osm` foi ignorado no versionamento por ser muito pesado e não ser necessário para rodar a simulação pronta).*

## 🚀 Como Executar

Para rodar esta simulação na sua máquina, você precisa ter o SUMO instalado.

1. Abra o terminal.
2. Navegue até esta pasta:
   ```bash
   cd Charging-in-street---SUMO
   ```
3. Inicie o SUMO via interface gráfica com a nossa configuração:
   ```bash
   sumo-gui -c osm.sumocfg
   ```
4. Quando a interface do SUMO abrir, aumente um pouco o **Delay** (no menu superior) para a simulação não passar rápido demais, e clique no ícone verde de **Play**.
