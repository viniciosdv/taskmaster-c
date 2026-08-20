<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=gradient&customColor_1=0a0a0a&customColor_2=2563eb&height=180&section=header&text=TaskMaster%20System&fontSize=40&fontColor=fff&animation=fadeIn&fontAlignY=38" alt="Banner TaskMaster" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C99-blue.svg?style=flat-square&logo=c&logoColor=white" alt="Linguagem C">
  <img src="https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-lightgrey.svg?style=flat-square" alt="Plataforma">
  <img src="https://img.shields.io/badge/Status-Concluído-success.svg?style=flat-square" alt="Status">
  <img src="https://img.shields.io/badge/License-MIT-green.svg?style=flat-square" alt="License">
</p>

---

## 📋 Sobre o Projeto TaskMaster System:

O **TaskMaster System** é um gerenciador de tarefas completo, eficiente e desenvolvido inteiramente em **Linguagem C**. Projetado para rodar diretamente via terminal, o sistema conta com persistência robusta de dados em arquivos binários, garantindo que suas informações fiquem seguras e intactas mesmo após fechar a aplicação.

---

## 🚀 Funcionalidades:

* ➕ **Cadastro de Tarefas:** Adicione títulos descritivos, níveis de prioridade e custos estimados de forma simples.
* 📂 **Listagem Organizada:** Visualize todas as suas pendências em um formato de tabela estruturado, exibindo status e prioridades claramente.
* ✅ **Conclusão de Tarefas:** Marque tarefas como concluídas rapidamente utilizando o ID exclusivo.
* 🗑️ **Exclusão Inteligente:** Remova tarefas do sistema com reorganização automática e dinâmica dos IDs.
* 💾 **Persistência em Arquivo:** Dados salvos de forma segura em `tarefas.bin`, preservando o histórico de uso.

---

## 🛠️ Tecnologias Utilizadas:

* **Linguagem:** C (Padrão C99)
* **Bibliotecas Padrão:** `stdio.h`, `stdlib.h`, `string.h`
* **Conceitos Aplicados:** Manipulação de arquivos binários, alocação de dados e estruturas (`struct`).

---

## ⚙️ Compilação e Execução:

Certifique-se de ter o compilador **GCC** instalado em sua máquina antes de prosseguir.

### Linux / macOS

Abra o seu terminal no diretório do projeto e execute os comandos abaixo:

```bash
# 1. Compilar o código fonte
gcc taskmaster.c -o taskmaster

# 2. Executar a aplicação
./taskmaster
