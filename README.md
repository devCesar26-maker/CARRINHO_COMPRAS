# Sistema de Carrinho de Compras (POO com Interfaces em C++)

**Aluno:** César de Araújo Oliveira
**Turma:** 2º Semestre – Ciência da Computação

Atividade Avaliativa de Programação Orientada a Objetos implementando interfaces, classe abstrata, herança e polimorfismo em C++.

## Estrutura do Projeto

- **`IOperacoesCarrinho`**: Interface com os contratos `adicionarItem`, `removerItem`, `consultarTotal` e `exibirCarrinho`.
- **`IDesconto`**: Interface com o contrato `aplicarDesconto`.
- **`Carrinho`**: Classe abstrata que implementa `IOperacoesCarrinho`, gerencia os dados encapsulados, a remoção de itens e o histórico de operações.
- **`CarrinhoComum`**: Subclasse de `Carrinho` com limite máximo de itens.
- **`CarrinhoPremium`**: Subclasse de `Carrinho` sem limite de itens que realiza `IDesconto` para aplicação de desconto percentual.

## Regras de Funcionamento

- O limite do Carrinho Comum conta unidades: a soma das quantidades de todos os produtos não pode ultrapassar o limite.
- Ao tentar adicionar um produto em um Carrinho Comum já cheio, o sistema avisa logo após o código do carrinho, sem pedir os dados do produto.
- Adicionar um produto que já está no carrinho soma a quantidade (o preço deve ser o mesmo).
- Ao remover um produto com mais de uma unidade, o sistema pergunta quantas unidades remover; se for a quantidade total, o produto sai do carrinho.
- O desconto do Carrinho Premium só pode ser aplicado uma vez e continua valendo se itens forem adicionados ou removidos depois.
- A taxa de desconto do Carrinho Premium é mantida entre 0% e 100%.
- Todas as operações são registradas no histórico, que pode ser consultado pelo menu.

## Validação de Entrada

- Campos numéricos só aceitam números válidos. Entradas como `abc`, `12abc` ou `2.5` (em campo inteiro) são rejeitadas e o programa pede o valor novamente.
- Campos de texto não aceitam entrada vazia.
- Preço e quantidade devem ser maiores que zero.
- A quantidade a remover deve estar entre 1 e a quantidade existente do produto.
- A soma de quantidades de um mesmo produto é recusada caso ultrapasse o limite do tipo `int`.

## Compilação e Execução

```bash
g++ main.cpp -o main
./main
```
