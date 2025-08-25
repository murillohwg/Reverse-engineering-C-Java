------------------------------------------------------------------------------------------------
# 🔍 Engenharia Reversa - Semana 6
Exemplos de engenharia reversa usando **C** e **Java**, com binários simples e senhas protegidas.

------------------------------------------------------------------------------------------------

## Estrutura do Repositório

reversing-semana6/
├── src/ # Código-fonte C
├── bin/ # Binários C
├── java/ # Código Java
├── Makefile # Compilação C
└── README.md

------------------------------------------------------------------------------------------------
## C - Binários##

# Compilação
```bash
make

#Execução
./bin/senha_v1 m0n0l1th ->  # Acesso concedido
./bin/senha_v2 r3versing!-> # Acesso negado

#Engenharia Reversa

strings → busca de textos no binário

ltrace → intercepta chamadas de biblioteca (strcmp)

strace → monitora syscalls (open, read, etc.)

Ghidra → análise do fluxo e descoberta da senha
 
------------------------------------------------------------------------------------------------

##Java - Bytecode##

#Código (java/Senha.java)
public class Senha {
    public static void main(String[] args) {
        if (args.length>0 && args[0].equals("javaR3verse"))
            System.out.println("Acesso concedido!");
        else
            System.out.println("Acesso negado.");
    }
}

#Compilação & Execução
cd java
javac Senha.java
java Senha teste      ->   # Acesso negado
java Senha javaR3verse ->  # Acesso concedido

#Engenharia Reversa
javap -c → bytecode detalhado
JD-GUI / Bytecode Viewer → reconstrói código-fonte

------------------------------------------------------------------------------------------------

##Resumo##
C -> análise de binários nativos(mais compelxo);
Java -> bytecode, mais fácil de reverter pois compila para BYTECODE;
Ferramentas Usadas -> strings, ltrace, strace, Ghidra, javap, JD-GUI, nano;

------------------------------------------------------------------------------------------------
