#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include "Creature.h"
#include "Hero.h"
#include "Ogre.h"
#include "Goblin.h"
using namespace std;

int lerInteiro(const string& mensagem, int minimo, int maximo){
    int numero;

    cout << mensagem;
    while(!(cin >> numero) || numero < minimo || numero > maximo){
        if(cin.eof()){
            cout << "\n";
            exit(0);
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Valor invalido! Digite novamente: ";
    }

    return numero;
}

int main(){
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "Para iniciarmos, digite as informacoes sobre o Heroi\n";
    string nome;

    cout << "NOME: ";
    while(getline(cin, nome) && nome.empty()){
        cout << "O nome nao pode ficar vazio. Digite novamente: ";
    }

    int vida = lerInteiro("VIDA: ", 1, numeric_limits<int>::max());
    int ataque = lerInteiro("ATAQUE: ", 1, numeric_limits<int>::max());

    Hero jogador(nome, vida, ataque);
    vector<Creature*> inimigos;
    inimigos.push_back(new Goblin());
    inimigos.push_back(new Ogre());
    inimigos.push_back(new Goblin());

    for(Creature* monstro : inimigos){
        if(!jogador.estaVivo()) break;

        cout << "\n========================================\n";
        cout << "Um " << monstro->getNome() << " selvagem aparece!\n\n";

        while(jogador.estaVivo() && monstro->estaVivo()){
            cout << "Sua vida: " << jogador.getVida() << " | Vida do " << monstro->getNome() << ": " << monstro->getVida() << "\n";
            cout << "Escolha sua acao:\n1. Atacar\n2. Defender\n";
            int escolha = lerInteiro("> ", 1, 2);

            if(escolha == 1){
                int dano = jogador.realizarAtaque();
                monstro->receberDano(dano);

                cout << "Voce ataca o " << monstro->getNome() << " causando " << dano << " de dano!\n";
            }
            else{
                jogador.setDefesa(true);
                cout << "Voce levanta seu escudo!\n";
            }

            if(monstro->estaVivo()){
                int acaoAleatoria = rand() % 2;
                int danoMonstro;
                int vidaAntes = jogador.getVida();

                if(acaoAleatoria == 0){
                    danoMonstro = monstro->realizarAtaque();
                    jogador.receberDano(danoMonstro);
                    cout << "O " << monstro->getNome() << " ataca voce causando " << vidaAntes - jogador.getVida() << " de dano!\n";
                }
                else{
                    danoMonstro = monstro->realizarAtaque() * 1.5;
                    jogador.receberDano(danoMonstro);
                    cout << "Que azar! O " << monstro->getNome() << " atacou voce com dano extra, causando " << vidaAntes - jogador.getVida() << " de dano!\n";
                }
            }
        }

        if(jogador.estaVivo()){
            cout << "Voce derrotou o " << monstro->getNome() << "!\n";
        }
        else{
            cout << "\nVoce foi derrotado, " << jogador.getNome() << "...  Fim de jogo!\n";
        }
    }

    if(jogador.estaVivo()){
        cout << "PARABENS, " << jogador.getNome() << "! Voce derrotou todos os monstros!\n\n";
    }

    for(Creature* m : inimigos){
        delete m;
    }
    inimigos.clear();

    return 0;
}
