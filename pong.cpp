#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Bat.h"
#include "Ball.h"
#include<sstream>
using namespace sf;

int main(){
	VideoMode vm(1920,1080);
	//create and open window for the game
	RenderWindow window(vm,"PONG");
	View view(FloatRect(0,0,1920,1080));
	window.setView(view);
	
	int score=0;
	int lives=3;
	Bat bat(1920/2,1080-20);
	Ball ball(1920/2,0);
	Text hud;
	bool coli = false;

	bool paused=true;
	
	Font font;
	font.loadFromFile("font/KOMIKAP_.ttf");
	hud.setFont(font);
	hud.setCharacterSize(75);
	hud.setFillColor(Color::White);
	hud.setPosition(20,20);
	Text messageText;
 	messageText.setFont(font);
    messageText.setString("Please Enter to Start");
    messageText.setCharacterSize(75);
    messageText.setFillColor(Color::White);
	FloatRect textRect= messageText.getLocalBounds();
    messageText.setOrigin((textRect.left + textRect.width)/2.0f, (textRect.top + textRect.height) /2.0f);
    messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);
    
    
    SoundBuffer hitBuffer;      //texture for soundBuffer
    hitBuffer.loadFromFile("sound/chop.wav");
    Sound hit;                 // sprite for sound
    hit.setBuffer(hitBuffer);
    
    SoundBuffer ootBuffer;
    ootBuffer.loadFromFile("sound/out_of_time.wav");
    Sound outOfTime;
    outOfTime.setBuffer(ootBuffer);
	

	Clock clock;

	Time dt;
	while (window.isOpen()){
		Event event;
		while(window.pollEvent(event)){
		//quit the game when the window is closed
			if(event.type==Event::Closed)
			window.close();
		}
		//handle the player quitting
	    if(Keyboard::isKeyPressed(Keyboard::Escape)){	
	    	window.close();
	    	}
	    if(Keyboard::isKeyPressed(Keyboard::Return)){
            paused=false;
            }
	if(Keyboard::isKeyPressed(Keyboard::Left)){
		bat.moveLeft();
	}
	else{
		bat.stopLeft();
	}
		
	if(Keyboard::isKeyPressed(Keyboard::Right)){
		bat.moveRight();
	}
	else{
		bat.stopRight();
	}
	
    dt = clock.restart();

	bat.update(dt);
	ball.update(dt);
	std::stringstream ss;
	ss<<"score : "<<score<<" Lives : "<<lives;
	hud.setString(ss.str());
	
	//hit bottom 
if(ball.getPosition().top>1080){
	ball.reboundBottom();
	lives--;
	outOfTime.play();
	if(lives<1){
		paused = true;
		ss<<"Game Over";
		hud.setString(ss.str());
		messageText.setString("No Lives!");
        FloatRect textRect =messageText.getLocalBounds();
        messageText.setOrigin((textRect.left+textRect.width)/2.0f,(textRect.top+textRect.height)/2.0f);
        messageText.setPosition(1920/2.0f,1080/2.0f);

		score=0;
		lives=3;
		ball.resetSpeed();
	}
}		

//hitting top
	if(ball.getPosition().top<0){
		ball.reboundBatOrTop();
		coli =false;
		
	}	
// hitting sides
	if(ball.getPosition().left<0||ball.getPosition().left+ball.getPosition().width>1920){
		ball.reboundSides();
	}
//hitting bat
if(ball.getPosition().intersects(bat.getPosition()) && coli==false){
	ball.reboundBatOrTop();
	score++;
	coli=true;
	hit.play();
}	
	
	window.clear();
	window.draw(hud);	
	window.draw(bat.getShape());
	window.draw(ball.getShape());
	if(paused){
            window.draw(messageText);
        }
	
	window.display();
	}
	}
