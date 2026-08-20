# 📋 TaskMaster System

Um gerenciador de tarefas completo, eficiente e desenvolvido inteiramente em **Linguagem C**, projetado para rodar via terminal com persistência de dados em arquivos binários.

---

## 🚀 Funcionalidades

- **➕ Cadastro de Tarefas:** Adicione títulos, descrições, níveis de prioridade e custos estimados.
- **📂 Listagem Organizada:** Visualize suas tarefas em formato de tabela com status e prioridades.
- **✅ Conclusão de Tarefas:** Marque pendências como concluídas utilizando o ID.
- **🗑️ Exclusão Inteligente:** Remova tarefas com reorganização automática de IDs.
- **💾 Persistência em Arquivo:** Dados salvos em `tarefas.bin`, mantendo a integridade ao fechar o programa.

---

## 🛠️ Tecnologias Utilizadas

- **Linguagem:** C (C99)
- **Bibliotecas:** `stdio.h`, `stdlib.h`, `string.h`
- **Técnica:** Manipulação de arquivos binários e estruturas (`struct`)

---

## ⚙️ Compilação e Execução

### Pré-requisitos
Certifique-se de ter o GCC instalado em sua máquina.

### Linux / macOS
```bash
# Compilar
gcc taskmaster.c -o taskmaster

# Executar
./taskmaster
