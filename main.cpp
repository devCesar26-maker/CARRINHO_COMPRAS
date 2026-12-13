#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <cstdlib>

using namespace std;

// INTERFACES

class IOperacoesCarrinho {
public:
    virtual ~IOperacoesCarrinho() {}

    virtual bool adicionarItem(string nome, double preco, int qtd) = 0;
    virtual bool removerItem(string nome) = 0;
    virtual double consultarTotal() = 0;
    virtual void exibirCarrinho() = 0;
};

class IDesconto {
public:
    virtual ~IDesconto() {}

    virtual void aplicarDesconto() = 0;
};

// CLASSE ABSTRATA: CARRINHO

class Carrinho : public IOperacoesCarrinho {
private:
    struct ItemCarrinho {
        string nome;
        double preco;
        int qtd;
        double subtotal() const { return preco * qtd; }
    };

    string codigo;
    string cliente;
    double total;
    vector<string> itens;
    vector<string> historico;
    vector<ItemCarrinho> produtos;
    string ultimaMensagem;

protected:
    void atualizarEstado() {
        itens.clear();
        for (size_t i = 0; i < produtos.size(); i++) {
            itens.push_back(produtos[i].nome +
                            " | Qtd: " + to_string(produtos[i].qtd) +
                            " | Unit: R$ " + formatarMoeda(produtos[i].preco) +
                            " | Subtotal: R$ " + formatarMoeda(produtos[i].subtotal()));
        }
        total = calcularTotalFinal(getTotalBruto());
    }

    virtual double calcularTotalFinal(double bruto) const {
        return bruto;
    }

    double getTotalBruto() const {
        double soma = 0.0;
        for (size_t i = 0; i < produtos.size(); i++) {
            soma += produtos[i].subtotal();
        }
        return soma;
    }

    long long getTotalUnidades() const {
        long long soma = 0;
        for (size_t i = 0; i < produtos.size(); i++) {
            soma += produtos[i].qtd;
        }
        return soma;
    }

    void registrarHistorico(const string& evento) {
        historico.push_back(evento);
    }

    void setMensagem(const string& msg) {
        ultimaMensagem = msg;
    }

    string formatarMoeda(double valor) const {
        ostringstream oss;
        oss << fixed << setprecision(2) << valor;
        return oss.str();
    }

    bool inserirProduto(const string& nome, double preco, int qtd) {
        for (size_t i = 0; i < produtos.size(); i++) {
            if (produtos[i].nome == nome) {
                if (produtos[i].preco != preco) {
                    string msg = "Produto '" + nome + "' ja esta no carrinho com outro preco (R$ " +
                                 formatarMoeda(produtos[i].preco) + ").";
                    setMensagem(msg);
                    registrarHistorico("Falha ao adicionar: " + msg);
                    return false;
                }
                if (produtos[i].qtd > numeric_limits<int>::max() - qtd) {
                    string msg = "Quantidade total de '" + nome + "' excede o limite permitido.";
                    setMensagem(msg);
                    registrarHistorico("Falha ao adicionar: " + msg);
                    return false;
                }
                produtos[i].qtd += qtd;
                atualizarEstado();
                registrarHistorico("Quantidade atualizada: " + nome + " (+" + to_string(qtd) +
                                   ", +R$ " + formatarMoeda(preco * qtd) + ").");
                setMensagem("Quantidade do produto atualizada.");
                return true;
            }
        }

        ItemCarrinho novo = {nome, preco, qtd};
        produtos.push_back(novo);
        atualizarEstado();
        registrarHistorico("Item adicionado: " + nome + " (x" + to_string(qtd) +
                           ") - +R$ " + formatarMoeda(preco * qtd) + ".");
        setMensagem("Produto adicionado com sucesso.");
        return true;
    }

    bool dadosItemValidos(const string& nome, double preco, int qtd) const {
        return !nome.empty() && preco > 0.0 && qtd > 0;
    }

    void exibirDadosBase() const {
        cout << "Codigo: " << codigo << " | Cliente: " << cliente << endl;
        cout << "Itens no carrinho (" << getTotalUnidades() << " un.):" << endl;
        if (itens.empty()) {
            cout << "  (Nenhum item adicionado)" << endl;
        } else {
            for (size_t i = 0; i < itens.size(); i++) {
                cout << "  " << (i + 1) << ". " << itens[i] << endl;
            }
        }
        cout << "Total atual: R$ " << formatarMoeda(total) << endl;
    }

public:
    Carrinho(string codigo, string cliente)
        : codigo(codigo), cliente(cliente), total(0.0) {
        registrarHistorico("Carrinho criado para o cliente " + cliente + ".");
    }

    virtual ~Carrinho() {}

    string getCodigo() const { return codigo; }
    string getCliente() const { return cliente; }
    string getUltimaMensagem() const { return ultimaMensagem; }

    virtual bool podeAdicionar() {
        return true;
    }

    virtual bool adicionarItem(string nome, double preco, int qtd) override = 0;

    bool removerItem(string nome) override {
        if (nome.empty()) {
            setMensagem("Nome do produto vazio.");
            registrarHistorico("Falha ao remover item: nome vazio.");
            return false;
        }

        for (size_t i = 0; i < produtos.size(); i++) {
            if (produtos[i].nome == nome) {
                double subtotal = produtos[i].subtotal();
                produtos.erase(produtos.begin() + i);
                atualizarEstado();
                registrarHistorico("Item removido: " + nome + " (-R$ " + formatarMoeda(subtotal) + ").");
                setMensagem("Produto removido com sucesso.");
                return true;
            }
        }

        setMensagem("Produto nao encontrado no carrinho.");
        registrarHistorico("Falha ao remover item '" + nome + "': produto nao encontrado.");
        return false;
    }

    int getQuantidadeProduto(const string& nome) const {
        for (size_t i = 0; i < produtos.size(); i++) {
            if (produtos[i].nome == nome) {
                return produtos[i].qtd;
            }
        }
        return 0;
    }

    bool removerQuantidade(string nome, int qtd) {
        for (size_t i = 0; i < produtos.size(); i++) {
            if (produtos[i].nome == nome) {
                if (qtd <= 0 || qtd > produtos[i].qtd) {
                    string msg = "Quantidade invalida: informe de 1 ate " + to_string(produtos[i].qtd) + ".";
                    setMensagem(msg);
                    registrarHistorico("Falha ao remover '" + nome + "': " + msg);
                    return false;
                }

                if (qtd == produtos[i].qtd) {
                    return removerItem(nome);
                }

                double subtotal = produtos[i].preco * qtd;
                produtos[i].qtd -= qtd;
                atualizarEstado();
                registrarHistorico("Quantidade removida: " + nome + " (-" + to_string(qtd) +
                                   ", -R$ " + formatarMoeda(subtotal) + ").");
                setMensagem("Quantidade removida com sucesso (restam " + to_string(produtos[i].qtd) + ").");
                return true;
            }
        }

        return removerItem(nome);
    }

    double consultarTotal() override {
        registrarHistorico("Consulta de total realizada: R$ " + formatarMoeda(total) + ".");
        return total;
    }

    void exibirHistorico() const {
        cout << "\n--- Historico do Carrinho [" << codigo << "] ---" << endl;
        for (size_t i = 0; i < historico.size(); i++) {
            cout << (i + 1) << ". " << historico[i] << endl;
        }
    }
};

// SUBCLASSE: CARRINHO COMUM

class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(string codigo, string cliente, int limiteItens)
        : Carrinho(codigo, cliente), limiteItens(limiteItens > 0 ? limiteItens : 1) {
        registrarHistorico("Tipo: Carrinho Comum (Limite de " + to_string(this->limiteItens) + " itens).");
    }

    bool podeAdicionar() override {
        if (getTotalUnidades() >= limiteItens) {
            string msg = "Carrinho cheio: limite de " + to_string(limiteItens) + " itens ja atingido.";
            setMensagem(msg);
            registrarHistorico("Tentativa de adicionar item bloqueada: " + msg);
            return false;
        }
        return true;
    }

    bool adicionarItem(string nome, double preco, int qtd) override {
        if (!dadosItemValidos(nome, preco, qtd)) {
            setMensagem("Dados invalidos (nome vazio, preco ou quantidade <= 0).");
            registrarHistorico("Falha ao adicionar item no Carrinho Comum: dados invalidos.");
            return false;
        }

        if (qtd > limiteItens - getTotalUnidades()) {
            string msg = "Limite de " + to_string(limiteItens) + " itens excedido (no carrinho: " +
                         to_string(getTotalUnidades()) + ", tentando adicionar: " + to_string(qtd) + ").";
            setMensagem(msg);
            registrarHistorico("Falha ao adicionar '" + nome + "': " + msg);
            return false;
        }

        return inserirProduto(nome, preco, qtd);
    }

    void exibirCarrinho() override {
        cout << "\n========================================" << endl;
        cout << "CARRINHO COMUM (Limite: " << limiteItens << " itens)" << endl;
        exibirDadosBase();
        cout << "========================================" << endl;
        registrarHistorico("Exibicao dos dados do Carrinho Comum realizada.");
    }
};

// SUBCLASSE: CARRINHO PREMIUM

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;
    bool descontoAplicado;

protected:
    double calcularTotalFinal(double bruto) const override {
        if (descontoAplicado) {
            return bruto * (1.0 - taxaDesconto / 100.0);
        }
        return bruto;
    }

public:
    CarrinhoPremium(string codigo, string cliente, double taxaDesconto)
        : Carrinho(codigo, cliente),
          taxaDesconto(taxaDesconto < 0.0 ? 0.0 : (taxaDesconto > 100.0 ? 100.0 : taxaDesconto)),
          descontoAplicado(false) {
        registrarHistorico("Tipo: Carrinho Premium (Desconto de " + formatarMoeda(this->taxaDesconto) + "%).");
    }

    bool adicionarItem(string nome, double preco, int qtd) override {
        if (!dadosItemValidos(nome, preco, qtd)) {
            setMensagem("Dados invalidos (nome vazio, preco ou quantidade <= 0).");
            registrarHistorico("Falha ao adicionar item no Carrinho Premium: dados invalidos.");
            return false;
        }
        return inserirProduto(nome, preco, qtd);
    }

    void aplicarDesconto() override {
        double bruto = getTotalBruto();
        if (bruto <= 0.0) {
            cout << "Aviso: Carrinho vazio, nenhum desconto aplicado." << endl;
            registrarHistorico("Tentativa de aplicar desconto com carrinho vazio.");
            return;
        }

        if (descontoAplicado) {
            cout << "Aviso: O desconto ja foi aplicado neste carrinho." << endl;
            registrarHistorico("Tentativa de aplicar desconto repetido (ja aplicado).");
            return;
        }

        descontoAplicado = true;
        double valorDesconto = bruto * (taxaDesconto / 100.0);
        atualizarEstado();

        cout << "Desconto de " << formatarMoeda(taxaDesconto) << "% aplicado! (-R$ "
             << formatarMoeda(valorDesconto) << ")" << endl;
        registrarHistorico("Desconto de " + formatarMoeda(taxaDesconto) +
                           "% aplicado (-R$ " + formatarMoeda(valorDesconto) + ").");
    }

    void exibirCarrinho() override {
        cout << "\n========================================" << endl;
        cout << "CARRINHO PREMIUM (Taxa de Desconto: " << formatarMoeda(taxaDesconto) << "%)" << endl;
        cout << "Desconto aplicado: " << (descontoAplicado ? "Sim" : "Nao") << endl;
        exibirDadosBase();
        cout << "========================================" << endl;
        registrarHistorico("Exibicao dos dados do Carrinho Premium realizada.");
    }
};

// FUNCOES AUXILIARES

int lerInteiro(const string& prompt) {
    string linha;
    while (true) {
        cout << prompt;
        if (!getline(cin, linha)) {
            exit(0);
        }
        istringstream iss(linha);
        int valor;
        if ((iss >> valor) && (iss >> ws).eof()) {
            return valor;
        }
        cout << "Entrada invalida! Digite um numero inteiro." << endl;
    }
}

double lerDouble(const string& prompt) {
    string linha;
    while (true) {
        cout << prompt;
        if (!getline(cin, linha)) {
            exit(0);
        }
        istringstream iss(linha);
        double valor;
        if ((iss >> valor) && (iss >> ws).eof()) {
            return valor;
        }
        cout << "Entrada invalida! Digite um valor numerico." << endl;
    }
}

string lerTexto(const string& prompt) {
    string texto;
    while (true) {
        cout << prompt;
        if (!getline(cin, texto)) {
            exit(0);
        }
        if (!texto.empty()) {
            return texto;
        }
        cout << "Entrada vazia! Digite um texto valido." << endl;
    }
}

Carrinho* buscarCarrinho(const vector<Carrinho*>& carrinhos, const string& codigo) {
    for (size_t i = 0; i < carrinhos.size(); i++) {
        if (carrinhos[i]->getCodigo() == codigo) {
            return carrinhos[i];
        }
    }
    return nullptr;
}

// PROGRAMA PRINCIPAL

int main() {
    vector<Carrinho*> carrinhos;
    int opcao = -1;

    do {
        cout << "\n================ MENU CARRINHO DE COMPRAS ================" << endl;
        cout << "1. Cadastrar Carrinho" << endl;
        cout << "2. Adicionar Produto ao Carrinho" << endl;
        cout << "3. Remover Produto do Carrinho" << endl;
        cout << "4. Consultar Total do Carrinho" << endl;
        cout << "5. Exibir Dados do Carrinho" << endl;
        cout << "6. Aplicar Desconto (Carrinho Premium)" << endl;
        cout << "7. Exibir Historico de Operacoes" << endl;
        cout << "0. Sair" << endl;
        cout << "==========================================================" << endl;

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: {
                string codigo = lerTexto("Codigo do carrinho: ");
                if (buscarCarrinho(carrinhos, codigo) != nullptr) {
                    cout << "Erro: Ja existe um carrinho cadastrado com esse codigo!" << endl;
                    break;
                }

                string cliente = lerTexto("Nome do cliente: ");
                int tipo = lerInteiro("Tipo (1 - Carrinho Comum | 2 - Carrinho Premium): ");

                if (tipo == 1) {
                    int limite = lerInteiro("Limite de itens do carrinho: ");
                    if (limite <= 0) {
                        cout << "Erro: O limite de itens deve ser maior que zero!" << endl;
                        break;
                    }
                    carrinhos.push_back(new CarrinhoComum(codigo, cliente, limite));
                    cout << "Carrinho Comum cadastrado com sucesso!" << endl;
                } else if (tipo == 2) {
                    double taxa = lerDouble("Taxa de desconto (%): ");
                    if (taxa <= 0.0 || taxa > 100.0) {
                        cout << "Erro: A taxa de desconto deve estar entre 0.01% e 100%!" << endl;
                        break;
                    }
                    carrinhos.push_back(new CarrinhoPremium(codigo, cliente, taxa));
                    cout << "Carrinho Premium cadastrado com sucesso!" << endl;
                } else {
                    cout << "Erro: Tipo de carrinho invalido!" << endl;
                }
                break;
            }

            case 2: {
                string codigo = lerTexto("Codigo do carrinho: ");
                Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
                if (carrinho == nullptr) {
                    cout << "Erro: Carrinho nao encontrado!" << endl;
                    break;
                }

                if (!carrinho->podeAdicionar()) {
                    cout << "Erro: " << carrinho->getUltimaMensagem() << endl;
                    break;
                }

                string nome = lerTexto("Nome do produto: ");
                double preco = lerDouble("Preco unitario (R$): ");
                int qtd = lerInteiro("Quantidade: ");

                if (carrinho->adicionarItem(nome, preco, qtd)) {
                    cout << carrinho->getUltimaMensagem() << endl;
                } else {
                    cout << "Erro: " << carrinho->getUltimaMensagem() << endl;
                }
                break;
            }

            case 3: {
                string codigo = lerTexto("Codigo do carrinho: ");
                Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
                if (carrinho == nullptr) {
                    cout << "Erro: Carrinho nao encontrado!" << endl;
                    break;
                }

                string nome = lerTexto("Nome do produto para remover: ");
                int existente = carrinho->getQuantidadeProduto(nome);

                bool removeu;
                if (existente > 1) {
                    int qtd = lerInteiro("Quantidade a remover (1 a " + to_string(existente) + "): ");
                    removeu = carrinho->removerQuantidade(nome, qtd);
                } else {
                    removeu = carrinho->removerItem(nome);
                }

                if (removeu) {
                    cout << carrinho->getUltimaMensagem() << endl;
                } else {
                    cout << "Erro: " << carrinho->getUltimaMensagem() << endl;
                }
                break;
            }

            case 4: {
                string codigo = lerTexto("Codigo do carrinho: ");
                Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
                if (carrinho == nullptr) {
                    cout << "Erro: Carrinho nao encontrado!" << endl;
                    break;
                }

                double total = carrinho->consultarTotal();
                cout << "Total atual do carrinho [" << codigo << "]: R$ "
                     << fixed << setprecision(2) << total << endl;
                break;
            }

            case 5: {
                string codigo = lerTexto("Codigo do carrinho: ");
                Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
                if (carrinho == nullptr) {
                    cout << "Erro: Carrinho nao encontrado!" << endl;
                    break;
                }

                carrinho->exibirCarrinho();
                break;
            }

            case 6: {
                string codigo = lerTexto("Codigo do carrinho: ");
                Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
                if (carrinho == nullptr) {
                    cout << "Erro: Carrinho nao encontrado!" << endl;
                    break;
                }

                IDesconto* carrinhoComDesconto = dynamic_cast<IDesconto*>(carrinho);
                if (carrinhoComDesconto != nullptr) {
                    carrinhoComDesconto->aplicarDesconto();
                } else {
                    cout << "Erro: Este carrinho nao possui suporte a desconto (apenas Carrinho Premium)." << endl;
                }
                break;
            }

            case 7: {
                string codigo = lerTexto("Codigo do carrinho: ");
                Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
                if (carrinho == nullptr) {
                    cout << "Erro: Carrinho nao encontrado!" << endl;
                    break;
                }

                carrinho->exibirHistorico();
                break;
            }

            case 0:
                cout << "Encerrando o sistema..." << endl;
                break;

            default:
                cout << "Opcao invalida! Escolha uma opcao do menu." << endl;
                break;
        }
    } while (opcao != 0);

    for (size_t i = 0; i < carrinhos.size(); i++) {
        delete carrinhos[i];
    }
    carrinhos.clear();

    return 0;
}