
#include "raylib.h"
#include "bass.h"
#include <stdio.h>
#define WIDTH 900
#define HEIGTH 500
int main(void){
	const float buttonSize = 50; //float size for every button

	InitWindow(WIDTH, HEIGTH, "AudioPlayer");
	Image pause = LoadImage("resources/pause-Button.png");
	Image play = LoadImage("resources/play-button.png");
	
	//resizing images
	ImageResize(&pause, buttonSize,buttonSize);
	ImageResize(&play,buttonSize,buttonSize);
	//to texture
	Texture2D play_button = LoadTextureFromImage(play);
	UnloadImage(play);
	Texture2D pause_button = LoadTextureFromImage(pause);


	Texture2D activeTexture = pause_button;

	BASS_Init(-1,44100,0,NULL,NULL);//sets audio output

	float buttonHeight = ((float) HEIGTH/4)*3;
	float buttonWidth = buttonHeight;
//      PLAY BUTTON	
	Rectangle playSource = {0,0,buttonSize,buttonSize};
	Rectangle playBound = {(float) WIDTH/2,200,buttonSize,buttonSize}; //TODO positioning
	int playButtonState = 0;
	bool playButtonAction = false;

	
	Vector2 mousePoint = {0.0f,0.0f};
	SetTargetFPS(60);
	HSTREAM stream = BASS_StreamCreateFile(0,"godfrey.mp3",0,0,0);//creates a stream and could also be channel
	BASS_ChannelPlay(stream,1); //plays the in parameter given stream/channel/music


	while(!WindowShouldClose()){
		mousePoint = GetMousePosition();

		
		BeginDrawing();
		ClearBackground(GetColor(0x4d5156));
		DrawTexturePro(activeTexture,playSource,playBound,(Vector2){0,0},0, WHITE);
		if(CheckCollisionPointRec(mousePoint,playBound))
		{
			if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) playButtonState = 2;
			else playButtonState = 1;

			if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
			       	if(!playButtonAction){//PLAY zustand
					BASS_ChannelPause(stream);
					playButtonAction = true;
					activeTexture = play_button;
				}
				else{
					BASS_ChannelPlay(stream,0);
						
					playButtonAction=false;
					activeTexture = pause_button;
				}
			}
		}

		EndDrawing();
	}
	
	return 0;
}	
