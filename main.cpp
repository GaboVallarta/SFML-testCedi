#include <SFML/Graphics.hpp>
#include "Personaje.hpp"
#include "Enemigo.hpp"
#include "Plataformas.hpp"
#include "Armas.hpp"
#include "back.hpp"
#include "Obstaculos.hpp"
#include "Boss.hpp"
#include <iostream>
#include <vector>
#include<stdlib.h>
#include<time.h>
#include <fstream>
#include <SFML/Audio.hpp>
using namespace sf;




void Juego(RenderWindow &window, Personaje &adan){

    
    for(int i=0;i<3;i++){
        int primero=(rand() %350)+1000;
        Enemigo* serpiente= new Rapido(primero);
        
    }

    
    vector<Principal*>dropeadas;
    vector<Plataforma> plataformeo;


    

  
    
    vector<int>lista;
    
    for(int i=0;i<10;i++){
        otra:
        int random=rand()%plataformeo.size();
        for(int j=0;j<lista.size();i++){
            if(lista[i]==random)goto otra;
        }
        Volador* nuevoEnemigo= new Volador(Vector2f{plataformeo[random].actualTexture.getPosition().x+40,plataformeo[random].actualTexture.getPosition().y-70 });
        

    } 

    Fondo atras;
    int x=0,y=0;

    int ultima=0;
    
    bool recargar=false;
    int dash=0;
   
    bool presion=false;
    
    bool si=false;
    Plataforma* tocando;

    

    adan.drawTo(window);
    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            if(adan.boss==false){
                if(event.type==Event::KeyPressed){
                
                
                if(event.key.code==Keyboard::A ){
                    if(adan.tatekieto==false) x=-1;
                    adan.vista.x=-1;
                    ultima=adan.vista.x;
                    presion=true;
                    adan.actualTexture.setTexture(adan.espejo);
                    adan.actualTexture.setTextureRect(IntRect(18,17,13,17));
                    
                    
                    
                    
                }
                if(event.key.code==Keyboard::D){
                    if(adan.tatekieto==false)x=1;
                    adan.vista.x=1;
                    ultima=adan.vista.x;
                    presion=true;
                    adan.actualTexture.setTexture(adan.stmTexture);
                    adan.actualTexture.setTextureRect(IntRect(30,20,13,17));
                   
                    
            
                    
                    
                    
                }
                /// TAMPOCO ESTO, ES QUE NOS DA DOBLE SALTO
                if(event.key.code==Keyboard::Space  && adan.salto==true ){ // si presionas y puede saltar
                    
                  
                    adan.salto=false;
                                     
                }
                if(event.key.code==Keyboard::W){ /// tecla de comprobacion
                    adan.vista.y=-1;

                }
                if(event.key.code==Keyboard::S){ /// tecla de comprobacion
                    adan.vista.y=1;
                    

                }
                if(event.key.code==Keyboard::I){ /// tecla de comprobacion
                  
                    cout<<atras.getA()<<" "<<adan.actualTexture.getPosition().y<<endl;
                    
                }
                if(event.key.code==Keyboard::R){
                    recargar=true;
                }
                if(event.key.code==Keyboard::LShift){
                    adan.tatekieto=true;
                }
                if(event.key.code==Keyboard::Left){
                    adan.shot(adan.vista,ultima);
                }
                if(event.key.code==Keyboard::E){
                    if(adan.pistola!=nullptr)adan.pistola->especial(x,dash);
                }
                if(event.key.code==Keyboard::Q){ ///dropear arma--
                    //if(adan.pistola!=nullptr)adan.pistola->tirada=true;
                   
                }
                


                


            }else if(event.type==Event::KeyReleased){// para que no se queden haciendo algo infinitamente
                
                if(event.key.code == Keyboard::A) {
                    if(x==-1)x=0;
                    presion=false;
                    if(!event.key.code==Keyboard::W || !event.key.code==Keyboard::S)adan.vista.x=0; // esto hace que no se muevan si está parado, pero si no lo ponemos entonces no puede disparar para arriba
                }
                if( event.key.code == Keyboard::D ) {
                    if(x==1)x=0;
                    presion=false;
                    if(!event.key.code==Keyboard::W||!event.key.code==Keyboard::S)adan.vista.x=0;
                }
                //if(event.key.code == Keyboard::S) y=0;
                if(event.key.code==Keyboard::W ) adan.vista.y=0;
                if(event.key.code==Keyboard::S )adan.vista.y=0;
                if(event.key.code == Keyboard::LShift) adan.tatekieto=false;
                if(event.key.code == Keyboard::A && event.key.code == Keyboard::D && event.key.code==Keyboard::W && event.key.code==Keyboard::S) adan.vista.x=ultima; // no funciona
               
            }


            }
            
            
            
        }
        if(adan.boss==false){
            ///EFRA NO TOQUES ESTO 
        si=false;
        for(int i=0;i<plataformeo.size();i++){
            if(plataformeo[i].toca(adan)){
                si=true;
                
                tocando=&plataformeo[i];
            }

        }
        if(adan.actualTexture.getPosition().y<400 && adan.salto==true && !si){
            
            y=1;
           
        }else {
            if(!adan.salto){
                adan.saltar(y);
            }

            if(si && adan.salto){
                y=0;
                adan.contSalto=0;

            }else{
                if(si){
                    si=false;
                    
                    
                }
                
            }
                
            if(adan.actualTexture.getPosition().y==400 && adan.salto){
            
                y=0;
                adan.contSalto=0;
            }
        }
            
         
        /// NADA DE ESTO

        if(recargar==true && adan.pistola!=nullptr){
            adan.recargar(recargar);
        }

        
        if(adan.pistola!=nullptr && adan.pistola->desplazar==true && dash<20){
            
            if(x==0)x=adan.vista.x;
            if(dash==0)x=x*3;
            dash++;
            
            cout<<x<<" "<<dash<<" "<<adan.pistola->desplazar<<endl;
            
        }else if(dash==20 && adan.pistola!=nullptr){ 
            if(adan.pistola!=nullptr)adan.pistola->desplazar=false;
            dash=0;
            cout<<adan.vista.x<<endl;

            if(presion==false){
                x=0;
            }else{
                x=adan.vista.x;
            }
            cout<<x<<endl;
        }
        adan.update(x,y,atras);
        
        
        
        atras.drawTo(window);
        if(!adan.muerto)adan.drawTo(window);
        if(adan.pistola!=nullptr)adan.pistola->drawTo(window);
       
        
        
        
        


        
        
        window.display();
        }
        if(adan.boss){
            
            window.clear();
          //  finalizar.fin(window);
            window.display();
            return;
        }
        if(adan.muerto){
            window.clear();
            
            return;
        }
    }

}


typedef struct record {
    char char1;
    char char2;
    char char3;

    float score;

} registro;



void createEmpty() {

    std::string filename = "assets/score.bin";

    std::cout << "Creating empty records\n";

    registro registro1;


    registro1.char1 = ' ';
    registro1.char2 = ' ';
    registro1.char3 = ' ';

    registro1.score = 0.0f;


    std::ofstream out(filename, std::ios::binary);


    for (int i = 0; i < 5; i++) {
        out.write(reinterpret_cast<const char*>(&registro1), sizeof(registro));
    }

    out.close();

}


// 


int main()
{
    RenderWindow window(VideoMode(500, 500), "le contre");
    window.setFramerateLimit(1000);
    Personaje adan(100);
    int x=1;
    bool escribir;
    Inicio iniciador;
    //createEmpty();
    while(window.isOpen()){
        Event event;
        iniciador.drawTo(window);
        while(window.pollEvent(event)){
            if(event.type==Event::Closed)
                window.close();
            if(event.type==Event::KeyPressed){
                if(event.key.code==Keyboard::W ){
                    x--;
                }
                if(event.key.code==Keyboard::S ){
                    x++;
                }
                if(event.key.code==Keyboard::Enter){
                    if(x==1){
                        Juego(window,adan);
                        if(adan.boss){
                            //readAndWriteNames(escribir,adan);
                        }
                        window.close();
                    }
                    if(x==2){
                         escribir=false;
                        //readAndWriteNames(escribir,adan);
                        escribir=true;
                       
                    }
                    if(x==3){
                        window.close();
                    }
                }
            }
            window.clear();
            iniciador.interaccion(x);
            iniciador.drawTo(window);
            window.display();
        }
    }
    //Juego(window,adan);
    return 0;
}