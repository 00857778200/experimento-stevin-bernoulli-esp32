# Códigos do experimento de Stevin e Bernoulli

Este repositório reúne dois sketches Arduino para ESP32, destinados a um experimento de mecânica dos fluidos com sensor de pressão MPX5010 e transmissão de dados por Bluetooth Serial.

## Conteúdo

- [`stevin/stevin.ino`](stevin/stevin.ino): compara a pressão hidrostática teórica pela lei de Stevin com a pressão medida e estima a cota equivalente, exibindo também o erro relativo.
- [`bernoulli/bernoulli.ino`](bernoulli/bernoulli.ino): calcula a diferença de pressão, a carga hidráulica equivalente e a velocidade teórica de saída pela relação de Torricelli.

## Hardware e ambiente

Os programas foram escritos para ESP32 e usam o GPIO 34 como entrada analógica do sensor. A comunicação Bluetooth Serial é iniciada com os nomes `BARRAGEM_ESP32` e `BERNOULLI_ESP32`, respectivamente. É necessária uma placa ESP32 compatível com a biblioteca `BluetoothSerial` e o core Arduino-ESP32.

Os parâmetros de offset, sensibilidade, fator de calibração, densidade da água e gravidade estão definidos no início de cada sketch. No código de Stevin, ajuste `profundidadeInseridaCm` à cota utilizada no ensaio.

## Uso

Abra o arquivo `.ino` correspondente na Arduino IDE, selecione uma placa ESP32 compatível, confira a ligação e a faixa elétrica do sensor e carregue o programa. Os resultados aparecem no Monitor Serial e também são enviados via Bluetooth Serial.

## Nota sobre as correções

A formatação foi organizada para facilitar leitura. Conforme acordado para a publicação, foi corrigido o erro de declaração `float float erro` para `float erro` no sketch de Stevin e incluído `<math.h>` nos dois arquivos.

## Artigo científico

Os códigos foram fornecidos como material de um experimento contido em artigo científico. Os dados bibliográficos do artigo não constavam no arquivo recebido; acrescente aqui a referência completa e o DOI/link do artigo, se desejar.

## Licença

Nenhuma licença de software foi especificada. A publicação pública permite acesso ao conteúdo, mas não concede explicitamente direitos de reutilização, modificação ou redistribuição. Consulte o autor antes de reutilizar o código.
