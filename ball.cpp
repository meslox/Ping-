#include <iostream>
#include <raylib.h>

int playerscore =0;
int botscore = 0;
bool  gameover = false;


class Ball{
public:
	int radius;
	float x;
	float y;
	float speed_x;
	float speed_y;
	float gravity;
	bool outside;
	Sound sound;


	void Draw(){
		DrawCircle(x,y,radius,WHITE);
	}
	void update(){

		x += speed_x;
		y += speed_y;
		if ((y + radius)>=(GetScreenHeight()-10) || (y - radius)<= 10) {
			speed_y *= -1;
			PlaySound(sound);
		}
		//if ((x + radius)>=GetScreenWidth() || (x - radius)<= 0) speed_x *= -1;
		if (x - 2*radius >= GetScreenWidth() || x + 2*radius <= 0){
			WaitTime(1);
			x = GetScreenWidth()/2;
			y = GetScreenHeight()/2;
			int rand = GetRandomValue(0,1);
			if (rand == 1) speed_y *= -1;

			speed_x *= -1;
			outside = true;

		}

		
	}
};


class Bat : public Ball{
public:

	float bat_y;
	float bat_x;
	float bat_speed;
	float width;
	float height;
	Color color;

	void Draw(){
		DrawRectangle(bat_x,bat_y,width,height,color);
	}

	void update(){
		if ((bat_y+100) >= GetScreenHeight() ) bat_y = (GetScreenHeight()-100);
		if ((bat_y) <= 0) bat_y = 0;
		if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W) ) bat_y -= bat_speed;
		if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) bat_y += bat_speed;
		if (outside){
			bat_x = GetScreenWidth()-25;
			bat_y = GetScreenHeight()/2-50;
		}

	}
		

};

class Bot : public Ball{
public:
	float bot_y;
	float bot_x;
	float bot_speed;
	float width;
	float height;
	Color color;

	void Draw(){
		DrawRectangle(bot_x,bot_y,width,height,color);
	}
	void update( float ball_y ,float ball_x){
		if ((bot_y+height/2) > ball_y && ball_x < GetScreenWidth()/2) bot_y -= bot_speed;
		if ((bot_y+height/2) < ball_y && ball_x < GetScreenWidth()/2) bot_y += bot_speed;
		//std::cout<<ball_y<<"\n";
		if (outside){
			bot_x = GetScreenWidth()-25;
			bot_y = GetScreenHeight()/2-50;
		}
	}
};

int win_check(int playerscore ,int botscore){
	if (playerscore == 5){
		
		gameover = true;
		return 1;
	}
	if (botscore == 5){
		 // to fix the wait time
		DrawText("YOU LOSS",GetScreenWidth()/2-225,GetScreenHeight()/2-50,100,RED);
		gameover = true;
		return 0;
	
	}
	return 2;
}



Ball ball;
Bat player;
Bot bot; 

int main(){
	const int Win_width = 1200;
	const int Win_height = 800;
	const int circle_raduis = 30 ;
	

	Color blue = BLUE;
	Color win1 = {11, 9, 10, 204};
	InitWindow(Win_width,Win_height,"Ping");
	InitAudioDevice();
	SetTargetFPS(60);
	Sound bounce = LoadSound("Audio/bounce1.wav");
	Sound p_score = LoadSound("Audio/playerscore.wav");
	Sound b_score = LoadSound("Audio/botscore.wav");
	Music game_music = LoadMusicStream("Audio/gamemusic1.mp3");
	int who_win = 2;


	bool fps = false;

	ball.x = Win_width/2;
	ball.y = Win_height/2;
	ball.radius = 15;
	ball.speed_y=7.0f;
	ball.speed_x=7.0f;
	ball.gravity=2.0f;
	float speed_rate = 0.0f;



	player.bat_x=Win_width-25;
	player.bat_y=Win_height/2 -50;
	player.bat_speed=5.5f;
	player.width = 10.0f;
	player.height = 100.0f;
	player.color = blue;

	bot.bot_x=25;
	bot.bot_y=Win_height/2 - 50;
	bot.bot_speed=player.bat_speed;
	bot.width = 10.0f;
	bot.height = 100.0f;
	bot.color = (Color) RED;
	ball.outside = false;
	ball.sound= LoadSound("Audio/bounce1.wav");
	PlayMusicStream(game_music);


	while (!WindowShouldClose()){
		ClearBackground(BLACK);
		BeginDrawing();
		DrawRectangle(Win_width/2,0,Win_width,Win_height,(Color)win1);
		DrawLine(Win_width/2, 0, Win_width/2, Win_height, GREEN);
		DrawCircle(Win_width/2,Win_height/2,5,WHITE);
		DrawCircleLines(Win_width/2, Win_height/2, 100, WHITE);
		DrawRectangle(0,0,Win_width,10,GREEN);
		DrawRectangle(0,Win_height-10,Win_width,10,GREEN); // 



		ball.Draw();
		player.Draw();
		bot.Draw();
		//PlaySound(game_music);

		if (!gameover){
			player.update();
			ball.update();
			bot.update(ball.y,ball.x);
			who_win=win_check(playerscore,botscore);
			if (ball.speed_x >= 0)ball.speed_x += speed_rate;
			if (ball.speed_x < 0)ball.speed_x -= speed_rate;
			if (ball.speed_y >= 0)ball.speed_y += speed_rate;
			if (ball.speed_y < 0)ball.speed_y -= speed_rate;
			//PlayMusicStream(game_music);
			UpdateMusicStream(game_music);



		}

		if (who_win == 1)DrawText("YOU WIN",GetScreenWidth()/2-225,GetScreenHeight()/2-50,100,BLUE);
		if (who_win == 0)DrawText("YOU LOSS",GetScreenWidth()/2-225,GetScreenHeight()/2-50,100,RED);

		int currentKeyPressed = GetKeyPressed();

		if (gameover && currentKeyPressed != 0){
			ball.speed_x=7.0f;
			ball.speed_y=7.0f;
			player.bat_x=Win_width-25;
			player.bat_y=Win_height/2 -50;

			bot.bot_x=25;
			bot.bot_y=Win_height/2 - 50;

			playerscore =0;
			botscore = 0; 
			gameover=false;
		}

		DrawText(TextFormat("%i",botscore),Win_width/2-100,20,50,Fade(WHITE, 0.5f));
		DrawText(TextFormat("%i",playerscore),Win_width/2+80,20,50,Fade(WHITE, 0.5f));

		if (CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{Win_width+35,0,10,Win_height})) {
			botscore++;
			ball.outside = true;
			PlaySound(b_score);
			ball.speed_x=7.0f;
			ball.speed_y=7.0f;

		}
		if (CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{-45,0,10,Win_height})) {
			playerscore++;
			PlaySound(p_score);
			ball.outside = true;
			ball.speed_x=-7.0f;
			ball.speed_y=-7.0f;
		}
		if (ball.x<= Win_width || ball.x >= 0) ball.outside =false;


		if (CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{player.bat_x,player.bat_y,player.width,player.height})) {
			ball.speed_x *= -1;
			PlaySound(bounce);
		}
		if (CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{bot.bot_x,bot.bot_y,bot.width,bot.height})) {
			ball.speed_x *= -1;
			PlaySound(bounce);
		}

		if (ball.x > Win_width+130 || ball.x < -130){
			player.bat_x=Win_width-25;
			player.bat_y=Win_height/2 -50;
			bot.bot_x=25;
			bot.bot_y=Win_height/2 - 50;
		}

		if (IsKeyPressed(KEY_F) && IsKeyDown(KEY_LEFT_CONTROL)){
			if (fps == false){
				fps = true;
			}
			else fps = false;
		}

		if (fps) DrawFPS(10,15);
		
		EndDrawing();
	}
	UnloadMusicStream(game_music);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}
