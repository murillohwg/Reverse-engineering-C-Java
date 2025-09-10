# Análise de Engenharia Reversa em C e Java

### 1. Objetivo do Projeto

Este projeto demonstra o processo de engenharia reversa em dois tipos de executáveis: um binário nativo compilado de C e um arquivo bytecode de Java. O objetivo é analisar programas simples, identificar a lógica de validação de senha e extrair o segredo, utilizando diferentes ferramentas e técnicas para cada plataforma.

O estudo compara a complexidade e as abordagens necessárias para reverter código de baixo nível (C) versus código gerenciado que roda em uma máquina virtual (Java).

---

### 2. Análise do Binário em C (`senha_v1`)

O alvo em C é um programa simples que solicita uma senha via linha de comando e a valida.

#### **Estrutura e Compilação**
* **Código-fonte:** `src/`
* **Binários:** `bin/`
* **Compilação:** `make`

#### **Processo de Análise e Descoberta**

A investigação seguiu uma abordagem metódica, do mais simples ao mais complexo:

1.  **Análise de Strings:** A primeira tentativa foi usar o comando `strings` para buscar por texto legível dentro do binário.
    ```shell
    strings ./bin/senha_v1
    ```
    Nenhuma senha foi encontrada em texto claro, indicando que ela não estava "hardcoded" de forma óbvia.

2.  **Rastreamento de Chamadas de Biblioteca (`ltrace`):** O próximo passo foi monitorar as chamadas de biblioteca durante a execução. A ferramenta `ltrace` revelou uma pista crucial:
    ```shell
    ltrace ./bin/senha_v1 teste
    # Saída revela uma chamada a strcmp("teste", "m0n0l1th")
    ```
    A chamada para `strcmp` confirmou que a entrada do usuário era diretamente comparada com a senha correta. A senha era **`m0n0l1th`**.

3.  **Análise Estática com Ghidra:** Para validar a descoberta e entender o fluxo do programa, o binário foi aberto no Ghidra. A descompilação da função `main` mostrou claramente a lógica de comparação e a string da senha.

    > **[INSERIR SCREENSHOT AQUI]** - *Uma imagem do código descompilado no Ghidra mostrando a função `main` e a chamada `strcmp` com a senha "m0n0l1th".*

---

### 3. Análise do Bytecode em Java (`Senha.java`)

O alvo em Java é uma classe que realiza uma validação de senha similar.

#### **Estrutura e Compilação**
* **Código-fonte:** `java/Senha.java`
* **Compilação:** `javac Senha.java`

#### **Processo de Análise e Descoberta**

A natureza do bytecode Java torna o processo de reversão mais direto:

1.  **Análise de Bytecode (`javap`):** A ferramenta `javap -c` foi usada para visualizar as instruções de bytecode. A análise mostrou a instrução `ldc` carregando a string da senha na memória para a comparação.

2.  **Descompilação com JD-GUI:** Para uma visão ainda mais clara, o arquivo `.class` foi aberto no JD-GUI. A ferramenta reconstruiu o código-fonte original quase perfeitamente, revelando a senha em texto claro na estrutura `if`. A senha era **`javaR3verse`**.

    > **[INSERIR SCREENSHOT AQUI]** - *Uma imagem do código descompilado no JD-GUI ou Bytecode Viewer mostrando a classe `Senha` com a condição `if` e a senha "javaR3verse".*

---

### 4. Conclusão e Aprendizados

Este projeto prático destacou as diferenças fundamentais entre a engenharia reversa de código nativo e de bytecode:

* **C (Nativo):** Exige um entendimento mais profundo de como o código interage com o sistema operacional e a memória. Ferramentas como `ltrace` e debuggers são essenciais para análise dinâmica, enquanto descompiladores como o Ghidra são poderosos, mas nem sempre perfeitos.
* **Java (Bytecode):** A compilação para um formato intermediário (bytecode) que contém metadados ricos torna a descompilação muito mais eficaz. Na maioria dos casos, é possível reconstruir uma versão quase idêntica do código-fonte original, tornando a descoberta de segredos mais trivial se não houver ofuscação.

**Ferramentas Utilizadas:** `strings`, `ltrace`, `strace`, `Ghidra`, `javap`, `JD-GUI`.
