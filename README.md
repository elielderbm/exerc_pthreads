# exerc_pthreads

Aplicação em C que simula comunicação entre múltiplas tarefas usando **Pthreads** e **semáforos**.  

- **Thread 1 (Produtora)**: insere inteiros em um buffer circular de 10 posições.  
- **Threads 2 e 3 (Consumidoras)**: consomem alternadamente os dados do buffer.  
- A sincronização e alternância de consumo é feita **somente com semáforos**, sem uso de variáveis globais.  

---

## 🔧 Pré-requisitos

- **Docker Desktop** ou ambiente Linux/WSL
- **GCC** e **pthread** (no caso de execução direta)
- Ambiente compatível com shell: PowerShell, Git Bash ou WSL

---

## 📦 Como executar

### 🟢 Linux / WSL / Git Bash

```bash
chmod +x run.sh
./run.sh               # Compila e executa
./run.sh --delete      # Remove imagem Docker
./run.sh --help        # Mostra ajuda
```

### 🔵 Windows PowerShell

```powershell
Set-ExecutionPolicy Bypass -Scope Process -Force
.\run.ps1               # Compila e executa
.\run.ps1 --delete      # Remove imagem Docker
.\run.ps1 --help        # Mostra ajuda
```

---

## 📂 Estrutura do Projeto

```
exerc_pthreads/
├── src/
│   └── main.c          # Código-fonte em C
├── CMakeLists.txt      # Configuração de build
├── Dockerfile          # Ambiente Docker baseado em Ubuntu 24.04
├── run.sh              # Script para Unix-like (Bash)
├── run.ps1             # Script para PowerShell (Windows)
└── README.md
```

---

## 📌 Funcionamento

1. O **produtor** insere um dado no buffer e libera **somente** a thread consumidora da vez.  
2. Os **consumidores** esperam no seu semáforo exclusivo até serem liberados.  
3. Após consumir, liberam espaço no buffer.  
4. A alternância é feita pelo produtor usando apenas semáforos.  

---

## 📜 Exemplo de saída

```
[Produtor] Inseriu 1
[Consumidor 1] Consumiu 1
[Produtor] Inseriu 2
[Consumidor 2] Consumiu 2
[Produtor] Inseriu 3
[Consumidor 1] Consumiu 3
[Produtor] Inseriu 4
[Consumidor 2] Consumiu 4
...
```

---

## 🛠 Tecnologias usadas

- **C**  
- **Pthreads**  
- **Semáforos POSIX (`semaphore.h`)**  
- **Docker** (Ubuntu 24.04)  
- **CMake**  

---

## 🖥 Compilar sem Docker (Linux)

```bash
gcc -o exerc_pthreads src/main.c -lpthread
./exerc_pthreads
```

---

## 📦 Observações

- O código foi desenvolvido para fins didáticos, simulando sincronização e comunicação entre tarefas.  
- Nenhuma variável global é utilizada: todos os recursos compartilhados (buffer, semáforos, mutex) estão encapsulados em uma `struct` e passados como argumento para as threads.  
- O comportamento é determinístico no sentido de alternância entre consumidores, mas não garante tempos de execução iguais devido à natureza do agendador de threads do SO.  
