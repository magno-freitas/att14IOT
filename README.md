# Sistema de Monitoramento de Temperatura e Umidade com ESP32

## Descrição do Projeto
Sistema IoT para monitoramento de temperatura e umidade ambiente com controle automático de ventilação, acessível via interface web.

## Componentes Utilizados
- ESP32 DevKit V1
- Sensor DHT22 (temperatura e umidade)
- LEDs (verde, amarelo, vermelho)
- Relé 5V (controle do ventilador)
- Resistores 220Ω
- Protoboard e jumpers

## Funcionalidades
- Monitoramento em tempo real de temperatura e umidade
- Interface web responsiva
- Controle automático de ventilação baseado na temperatura
- Alertas visuais por LEDs
- Controle manual via interface web

## Estrutura do Projeto
```
att14IOT/
├── src/
│   └── main.cpp          # Código principal do ESP32
├── web/
│   ├── index.html        # Interface web
│   ├── style.css         # Estilos da interface
│   └── script.js         # JavaScript da interface
├── docs/
│   └── relatorio.md      # Relatório da atividade
├── circuit/
│   └── wokwi-project.txt # Configuração do circuito no Wokwi
└── README.md             # Este arquivo
```

## Como Usar
1. Abra o projeto no simulador Wokwi
2. Carregue o código no ESP32
3. Acesse a interface web pelo IP mostrado no monitor serial
4. Monitore temperatura e umidade em tempo real
5. Use os controles manuais conforme necessário