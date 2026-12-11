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


