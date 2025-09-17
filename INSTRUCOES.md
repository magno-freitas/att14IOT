# 🚀 INSTRUÇÕES PARA EXECUÇÃO DO PROJETO

## 📋 Pré-requisitos
- Navegador web moderno (Chrome, Firefox, Edge)
- Acesso à internet para usar o simulador Wokwi

## 🔧 Como Executar no Simulador Wokwi

### Passo 1: Acessar o Wokwi
1. Acesse: https://wokwi.com/projects/new/esp32
2. Faça login ou crie uma conta gratuita

### Passo 2: Configurar o Projeto
1. **Substituir o código:**
   - Apague o código padrão do editor
   - Copie todo o conteúdo do arquivo `src/main.cpp`
   - Cole no editor do Wokwi

2. **Adicionar componentes:**
   - Clique no botão "+" para adicionar componentes
   - Adicione os seguintes componentes:
     - DHT22 (Temperature & Humidity Sensor)
     - 3x LED (cores: verde, amarelo, vermelho)
     - 3x Resistor (220Ω)
     - Relay Module

### Passo 3: Fazer as Conexões
Conecte os componentes conforme o diagrama:

```
ESP32 → DHT22:
- 3V3 → VCC
- GND → GND  
- GPIO4 → SDA

ESP32 → LEDs (com resistores 220Ω):
- GPIO2 → LED Verde (Anodo)
- GPIO5 → LED Amarelo (Anodo)
- GPIO18 → LED Vermelho (Anodo)
- GND → Todos os catodos dos LEDs

ESP32 → Relé:
- GPIO19 → IN
- 3V3 → VCC
- GND → GND
```

### Passo 4: Executar a Simulação
1. Clique no botão "Start Simulation" (▶️)
2. Aguarde o ESP32 conectar ao Wi-Fi
3. No monitor serial, anote o endereço IP mostrado
4. Abra uma nova aba do navegador
5. Digite o IP no navegador (ex: http://192.168.1.100)

## 🌐 Usando a Interface Web

### Funcionalidades Disponíveis:
- **Monitoramento em Tempo Real:** Visualize temperatura e umidade atuais
- **Controle Automático:** Sistema liga/desliga ventilador automaticamente
- **Controle Manual:** Desative o modo automático para controle manual
- **Configuração de Limites:** Ajuste a temperatura limite para acionamento
- **Indicadores Visuais:** LEDs mostram status da temperatura

### Interpretação dos LEDs:
- 🟢 **Verde:** Temperatura baixa (< 20°C)
- 🟡 **Amarelo:** Temperatura normal (20-25°C)
- 🔴 **Vermelho:** Temperatura alta (> 25°C)

## 📱 Testando em Dispositivos Móveis
1. Com a simulação rodando, copie o IP do ESP32
2. No seu celular/tablet, conecte-se à mesma rede Wi-Fi
3. Abra o navegador móvel
4. Digite o IP do ESP32
5. A interface se adaptará automaticamente ao tamanho da tela

## 🧪 Cenários de Teste Sugeridos

### Teste 1: Monitoramento Básico
1. Inicie a simulação
2. Observe as leituras de temperatura e umidade
3. Verifique se os LEDs correspondem à temperatura atual

### Teste 2: Controle Automático
1. Configure o limite de temperatura para 23°C
2. No simulador, altere a temperatura do DHT22 para 25°C
3. Observe o acionamento automático do ventilador
4. Reduza a temperatura para 20°C
5. Verifique se o ventilador desliga automaticamente

### Teste 3: Controle Manual
1. Desative o modo automático
2. Use o botão "Manual" para ligar/desligar o ventilador
3. Observe que o sistema não responde mais à temperatura

### Teste 4: Interface Responsiva
1. Redimensione a janela do navegador
2. Teste em diferentes tamanhos de tela
3. Verifique se todos os elementos permanecem acessíveis

## 🔍 Solução de Problemas

### Problema: ESP32 não conecta ao Wi-Fi
**Solução:** No Wokwi, a conexão é automática. Aguarde alguns segundos.

### Problema: Interface web não carrega
**Solução:** 
1. Verifique se copiou o IP correto do monitor serial
2. Certifique-se de usar http:// (não https://)
3. Aguarde a inicialização completa do sistema

### Problema: Sensores não respondem
**Solução:**
1. Verifique as conexões no simulador
2. Reinicie a simulação
3. Confirme se o código foi copiado corretamente

### Problema: LEDs não acendem
**Solução:**
1. Verifique se os resistores estão conectados
2. Confirme as conexões dos GPIOs
3. Teste alterando a temperatura no simulador

## 📊 Dados de Exemplo
Durante os testes, você deve observar:
- **Temperatura:** Valores entre 15°C e 35°C
- **Umidade:** Valores entre 30% e 80%
- **Tempo de resposta:** Interface atualiza a cada 2 segundos
- **Controle automático:** Ventilador liga quando temperatura > limite configurado

## 💡 Dicas Importantes
1. **Mantenha o monitor serial aberto** para acompanhar mensagens de debug
2. **Teste diferentes valores** de temperatura no simulador DHT22
3. **Experimente diferentes limites** de temperatura na interface
4. **Observe o comportamento dos LEDs** em diferentes faixas de temperatura
5. **Teste a responsividade** redimensionando a janela do navegador

## 📝 Para o Relatório
Durante os testes, documente:
- Screenshots da interface web funcionando
- Imagens do circuito montado no Wokwi
- Comportamento do sistema em diferentes cenários
- Tempos de resposta observados
- Qualquer problema encontrado e como foi resolvido

## 🎯 Critérios de Sucesso
O projeto está funcionando corretamente quando:
- ✅ ESP32 conecta ao Wi-Fi e mostra IP no monitor serial
- ✅ Interface web carrega corretamente no navegador
- ✅ Dados de temperatura e umidade são exibidos e atualizados
- ✅ LEDs indicam corretamente as faixas de temperatura
- ✅ Controle automático funciona baseado no limite configurado
- ✅ Controle manual permite ligar/desligar ventilador
- ✅ Interface é responsiva em diferentes tamanhos de tela