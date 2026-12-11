#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <limits>


using namespace std;

// INTERFACES

class IOperacoesCarrinho{
public:
    virtual ~IOperacoesCarrinho(){}

    virtual bool adicionarItem(string nome, double preco,  int qtd)=0;
    virtual bool removerItem(string nome)=0; 
    virtual double consultarTotal()=0; 
    virtual void exibirCarrinho()=0; 
}; 

class IDesconto{
public:
    virtual ~IDesconto(){}

    virtual void aplicarDesconto() = 0;     
};

// CLASSE ABSTRATA: CARRINHO

class Carrinho: public IOperacoesCarrinho{
private: 
    string codigo; 
    string cliente;
    double total; 
    vector<string> itens; 
    vector<string> historico; 
    
protected:

    double getTotal() const{
        return total; 
    }

    void setTotal(double novoTotal){
        total=novoTotal;
    }

    int getQuantidadeRegistrosItens() const {
        return static_cast<int>(itens.size());
    }

    void adicionarItemNaLista(const string& descricaoItem){
        itens.push_back(descricaoItem);
    }

    void registrarHistorico(const string& evento){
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
        : codigo(codigo), cliente(cliente), total(0.0){
        registrarHistorico("Carrinho criado para o cliente "+cliente+ ".");
        }
    virtual ~Carrinho(){}

    string getCodigo() const{
        return codigo; 
    }

    string getCliente() const{
        return cliente; 
    }

    virtual bool adicionarItem(string nome, double preco, int qtd) override=0; 

    // Implementado na base: remove pelo nome e atualiza o total
    bool removerItem(string nome) override {
        if (nome.empty()) {
            registrarHistorico("Falha ao remover item: nome vazio.");
            return false;
        }

        string prefixo = nome + " | ";
        for (size_t i = 0; i < itens.size(); i++) {
            if (itens[i].find(prefixo) == 0) {
                // Extrai o subtotal do final da string ("... | Subtotal: R$ 100.00")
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

