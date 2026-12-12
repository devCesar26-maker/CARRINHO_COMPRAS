#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <limits>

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
    string codigo;
    string cliente;
    double total;
    vector<string> itens;
    vector<string> historico;

protected:
    double getTotal() const {
        return total;
    }

    void setTotal(double novoTotal) {
        total = novoTotal;
    }

    int getQuantidadeRegistrosItens() const {
        return static_cast<int>(itens.size());
    }

    void adicionarItemNaLista(const string& descricaoItem) {
        itens.push_back(descricaoItem);
    }

    void registrarHistorico(const string& evento) {
        historico.push_back(evento);
    }

    string formatarMoeda(double valor) const {
        ostringstream oss;
        oss << fixed << setprecision(2) << valor;
        return oss.str();
    }

    void exibirDadosBase() const {
        cout << "Codigo: " << codigo << " | Cliente: " << cliente << endl;
        cout << "Itens no carrinho (" << itens.size() << "):" << endl;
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

    string getCodigo() const {
        return codigo;
    }

    string getCliente() const {
        return cliente;
    }

    virtual bool adicionarItem(string nome, double preco, int qtd) override = 0;

    bool removerItem(string nome) override {
        if (nome.empty()) {
            registrarHistorico("Falha ao remover item: nome vazio.");
            return false;
        }

        string prefixo = nome + " | ";
        for (size_t i = 0; i < itens.size(); i++) {
            if (itens[i].find(prefixo) == 0) {
                size_t posSubtotal = itens[i].rfind("Subtotal: R$ ");
                double subtotal = 0.0;
                if (posSubtotal != string::npos) {
                    subtotal = stod(itens[i].substr(posSubtotal + 13));
                }

                total -= subtotal;
                if (total < 0.001) {
                    total = 0.0;
                }

                itens.erase(itens.begin() + i);
                registrarHistorico("Item removido: " + nome + " (-R$ " + formatarMoeda(subtotal) + ").");
                return true;
            }
        }

        registrarHistorico("Falha ao remover item '" + nome + "': produto nao encontrado.");
        return false;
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
        : Carrinho(codigo, cliente), limiteItens(limiteItens) {
        registrarHistorico("Tipo: Carrinho Comum (Limite de " + to_string(limiteItens) + " itens).");
    }

    bool adicionarItem(string nome, double preco, int qtd) override {
        if (nome.empty() || preco <= 0.0 || qtd <= 0) {
            registrarHistorico("Falha ao adicionar item no Carrinho Comum: dados invalidos.");
            return false;
        }

        if (getQuantidadeRegistrosItens() >= limiteItens) {
            registrarHistorico("Falha ao adicionar '" + nome + "': limite de " +
                               to_string(limiteItens) + " itens atingido.");
            return false;
        }

        double subtotal = preco * qtd;
        string descricao = nome + " | Qtd: " + to_string(qtd) +
                           " | Unit: R$ " + formatarMoeda(preco) +
                           " | Subtotal: R$ " + formatarMoeda(subtotal);

        adicionarItemNaLista(descricao);
        setTotal(getTotal() + subtotal);

        registrarHistorico("Item adicionado: " + nome + " (x" + to_string(qtd) +
                           ") - +R$ " + formatarMoeda(subtotal) + ".");
        return true;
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

public:
    CarrinhoPremium(string codigo, string cliente, double taxaDesconto)
        : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto) {
        registrarHistorico("Tipo: Carrinho Premium (Desconto de " + formatarMoeda(taxaDesconto) + "%).");
    }

    bool adicionarItem(string nome, double preco, int qtd) override {
        if (nome.empty() || preco <= 0.0 || qtd <= 0) {
            registrarHistorico("Falha ao adicionar item no Carrinho Premium: dados invalidos.");
            return false;
        }

        double subtotal = preco * qtd;
        string descricao = nome + " | Qtd: " + to_string(qtd) +
                           " | Unit: R$ " + formatarMoeda(preco) +
                           " | Subtotal: R$ " + formatarMoeda(subtotal);

        adicionarItemNaLista(descricao);
        setTotal(getTotal() + subtotal);

        registrarHistorico("Item adicionado: " + nome + " (x" + to_string(qtd) +
                           ") - +R$ " + formatarMoeda(subtotal) + ".");
        return true;
    }

    void aplicarDesconto() override {
        double totalAtual = getTotal();
        if (totalAtual <= 0.0) {
            cout << "Aviso: Carrinho vazio, nenhum desconto aplicado." << endl;
            registrarHistorico("Tentativa de aplicar desconto com carrinho vazio.");
            return;
        }

        double valorDesconto = totalAtual * (taxaDesconto / 100.0);
        setTotal(totalAtual - valorDesconto);

        cout << "Desconto de " << formatarMoeda(taxaDesconto) << "% aplicado! (-R$ "
             << formatarMoeda(valorDesconto) << ")" << endl;
        registrarHistorico("Desconto de " + formatarMoeda(taxaDesconto) +
                           "% aplicado (-R$ " + formatarMoeda(valorDesconto) + ").");
    }

    void exibirCarrinho() override {
        cout << "\n========================================" << endl;
        cout << "CARRINHO PREMIUM (Taxa de Desconto: " << formatarMoeda(taxaDesconto) << "%)" << endl;
        exibirDadosBase();
        cout << "========================================" << endl;
        registrarHistorico("Exibicao dos dados do Carrinho Premium realizada.");
    }
};