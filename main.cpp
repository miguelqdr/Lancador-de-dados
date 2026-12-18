#include <iostream>
#include <cstdio>
#include <string>
#include <vector>
#include <stdexcept>
#include "dados.hpp"

using namespace std;

int ResultFinder(string jogada);

int main(){

    string jogada;
    cout << "Defina a sua jogada no seguinte formato: XdYk(h/l)(+/-)Z" << endl;
    cout << "X = Quantidade de dados lançados" << endl;
    cout << "Y = Quantidade de lados do dado lançado" << endl;
    cout << "(h/l) = Significam, respectivamente, Highest ou Lowest. Representa se a jogada será com vantagem ou desvantagem" << endl;
    cout << "h = Jogadas com vantagem mantém o maior dado lançado" << endl;
    cout << "l = Jogadas com desvantagem mantém o menor dado lançado" << endl;
    cout << "(+/-)Z = Valor inteiro adicionado ou subtraído do resultado final (Pode ser omitido)" << endl;
    cout << "Digite sua jogada: ";
    cin >> jogada;

    try{
        int resultado = ResultFinder(jogada);
        cout << "Seu resultado foi: " << resultado << endl;
    } catch(const invalid_argument& e){
        cout << "Erro: " << e.what() << endl;
    }
    return 0;
}

int ResultFinder(string jogada){
    int DadosLancados = 0, TipoDado = 0, ValorExtra = 0;
    char TipoVantagem, Sinal;
    vector<int> Resultados;

        int lidos = sscanf(
        jogada.c_str(), "%dd%dk%c%c%d",
        &DadosLancados, &TipoDado, &TipoVantagem, &Sinal, &ValorExtra
    );

    if(lidos != 3 && lidos != 5){
        throw invalid_argument("Formato invalido. Use XdYk(h/l)(+/-)Z.");
    }
    
    if(DadosLancados <= 0){
        throw invalid_argument("A quantidade de dados deve ser maior que zero.");
    }
    if(TipoVantagem != 'h' && TipoVantagem != 'H' &&
        TipoVantagem != 'l' && TipoVantagem != 'L'){
            throw invalid_argument("Use 'h' para vantagem ou 'l' para desvantagem");
        }

    if(lidos == 3 && DadosLancados > 0){
        for(int i = 0; i < DadosLancados; i++){
            switch (TipoDado){
                case 4:
                    Resultados.push_back(d4());
                    break;
                case 6:
                    Resultados.push_back(d6());
                    break;
                case 8:
                    Resultados.push_back(d8());
                    break;
                case 10:
                    Resultados.push_back(d10());
                    break;
                case 12:
                    Resultados.push_back(d12());
                    break;
                case 20:
                    Resultados.push_back(d20());
                    break;
                case 100:
                    Resultados.push_back(d100());
                    break;
                default:
                    cout << "Tipo de dado inválido, tente novamente" << endl;
                    return -1;
            }
        }
        if(TipoVantagem == 'h' || TipoVantagem == 'H'){
            int maior = Resultados[0];
            for(size_t i = 0; i < Resultados.size(); i++){
                if(Resultados[i] > maior){
                    maior = Resultados[i];
                }   
            }
            return maior;
        }
        else if(TipoVantagem == 'l' || TipoVantagem == 'L'){
            int menor = Resultados[0];
            for(size_t i = 0; i < Resultados.size(); i++){
                if(Resultados[i] < menor){
                    menor = Resultados[i];
                }   
            }
            return menor;
        }
        return -1;

    }
    else if(lidos == 5 && DadosLancados > 0){
        for(int i = 0; i < DadosLancados; i++){
            switch (TipoDado){
                case 4:
                    Resultados.push_back(d4());
                    break;
                case 6:
                    Resultados.push_back(d6());
                    break;
                case 8:
                    Resultados.push_back(d8());
                    break;
                case 10:
                    Resultados.push_back(d10());
                    break;
                case 12:
                    Resultados.push_back(d12());
                    break;
                case 20:
                    Resultados.push_back(d20());
                    break;
                case 100:
                    Resultados.push_back(d100());
                    break;
                default:
                    throw invalid_argument("Tipo de dado inválido");
            }
        }
        if(TipoVantagem == 'h' || TipoVantagem == 'H'){
            int maior = Resultados[0];
            for(size_t i = 0; i < Resultados.size(); i++){
                if(Resultados[i] > maior){
                    maior = Resultados[i];
                }
            }
            switch (Sinal){
                case '+': 
                    return maior + ValorExtra;
                case '-':
                    return maior - ValorExtra;
                default:
                    throw invalid_argument("Sinal invalido. Use '+' ou '-'.");
            }
        }
        if(TipoVantagem == 'l' || TipoVantagem == 'L'){
            int menor = Resultados[0];
            for(size_t i = 0; i < Resultados.size(); i++){
                if(Resultados[i] < menor){
                    menor = Resultados[i];
                }
            }
            switch (Sinal){
                case '+': 
                    return menor + ValorExtra;
                case '-':
                    return menor - ValorExtra;
                default:
                    throw invalid_argument("Sinal invalido. Use '+' ou '-'.");
            }
        }
    }
    return -1;
}