//合格立上りエッジ版
/*
	仕様メモ：リセットがどこからでもかかるようにはしなくてもよい
	　by tabuchiT 260915
*/
/*
	制御プログラム
*/
typedef unsigned char	u_char;	//typedefにより長いunsignedのつづりをu_に再定義している
typedef unsigned long	u_long;

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "main.h"

/* 定数定義 */
#define GAME_TIME 30			//ゲームの制限時間(秒)
#define NORMAL_APPEAR_TIME 1000	//通常時のモグラ表示時間(ミリ秒)
#define FAST_APPEAR_TIME 600	//残り10秒になったときのモグラ表示時間(ミリ秒)
							//通常時より短くしてゲームを難化させる
#define INTERVAL_TIME 300		//モグラが消えてから次のモグラが
							//出るまでの時間(ミリ秒)
#define MAX_SCORE 99			//7セグLEDで表示できる得点の最大値
#define MIN_SCORE 0				//7セグLEDで表示できる得点の最小値

/* ゲーム状態 */
typedef enum{
	STATE_WAIT,		//スタート待ち
	STATE_GAME,		//ゲーム中
	STATE_GAMEOVER	//ゲーム終了後
} GameState;

/* グローバル変数 */
u_char porta,port4,port9,ex0=0x00,ex1=0x00,ex2=0x00;

/* グローバル変数2 */
u_char dataa=0, datab=0, position, value, isReleased, s_gameover, flg_sg=0, flg_init=0;
char num=-1, touch_position;
unsigned long timer, elapsed, nowtime, intv;
GameState game_state;   //現在のゲーム状態
char score;	            //現在の得点
u_char time_limit;      //ゲームの残り時間
char active_mole;		//現在モグラが出現しているマス番号
						// 9 11 13 15
						// 8 10 12 14
						// 1  3  5  7 
						// 0  2  4  6 
                        // ※-1の場合はモグラが出現していない
u_char mole_active;		//モグラが現在出現しているか
						//0: 出現していない、1:出現している
int appearance_time;	//モグラの表示時間(ミリ秒)
int interval_time;		//次のモグラが出現するまでの間隔(ミリ秒)
unsigned long game_start_time;	//ゲーム開始時刻
unsigned long mole_start_time;	//現在のモグラ出現時刻
unsigned long last_mole_time;	//前回モグラが消えた時刻

/* ﾌﾟﾛﾄﾀｲﾌﾟ宣言 */
void p4_init(void);
void p5_init(void);
void p8_init(void);
void p9_init(void);
void pA_init(void);
void ena_int(void);
int main(void);				

/* ﾌﾟﾛﾄﾀｲﾌﾟ宣言2 */
//タッチセンサ関係
char touch_get(void);
u_char statsw(void);
u_char retnsw(void);
//LED・ドット表示関係
void segm(u_char value);
void dclr(void);
void display_mole(u_char position);
void display_clear_mole(u_char position);
//音関係
void sound_hit(void);
void sound_miss(void);
void sound_start(void);
void sound_gameover(void);
void sound_reset(void);
//時間取得
//スコア処理
void add_score(u_char point);
//ゲーム初期化
void game_init(void);
//ｹﾞｰﾑ開始
void game_start(void);
//モグラ出現
void mole_appear(void);
//モグラ消滅
void mole_disappear(void);
//タッチ処理
void touch_process(void);
//残り時間更新
void time_update(void);
//難易度調整
void difficulty_update(void);
//モグラ処理
void mole_process(void);
//待機中の処理
void wait_process(void);
//ゲーム中の処理
void game_process(void);
//ゲームオーバー処理
void gameover_process(void);

/* 外部で定義済み */
extern void itu0_init(void);		
extern void start_clock(void);		//ITU0カウントをスタートする
extern void stop_clock(void);		//
extern void sleep_ms(u_long time);
extern u_long tclock;



/* 関数 */
/************************************************************************
 * 関数名
 *		void p4_init(void)
 * 機能
 *	Port4を初期化する
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void p4_init(void)
{
	P4DDR = P4DIR;	//P4ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝｾｯﾄ
	port4 = 0x00;	
	P4DR =	port4;	//74HC138 G1 H:出力有効 L:出力全てHI→74HC74ﾗｯﾁCLK
}

/************************************************************************
 * 関数名
 *		void p5_init(void)
 * 機能
 *	Port5を初期化する
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void p5_init(void)
{
	//ここにﾎﾟｰﾄ5を初期化するﾌﾟﾛｸﾞﾗﾑを記述
	P5DDR = P5DIR;	//P5ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝｾｯﾄ
}

/************************************************************************
 * 関数名
 *		void p8_init(void)
 * 機能
 *	Port8を初期化する(CS2ｱｻｰﾄ)
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void p8_init(void)
{
	//P8はCSと共有
	P8DDR = CS | P8DIR;	//CS1,CS2ｱｻｰﾄ,P8ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝｾｯﾄ
}

/************************************************************************
 * 関数名
 *		void p9_init(void)
 * 機能
 *	Port9を初期化する
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void p9_init(void)
{
	P9DDR = P9DIR;	//P9ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝｾｯﾄ
	port9 = 0x00;
	P9DR = port9;
}

/************************************************************************
 * 関数名
 *		void pA_init(void)
 * 機能
 *	PortAを初期化する
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void pA_init(void)
{
	PADDR = PADIR;	//PAﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝｾｯﾄ
	porta = 0x7b;	//PA2(SEL2)はLO
	PADR = porta;	//音源ﾎﾞｰﾄﾞ2曲選択端子全てHI
}

/************************************************************************
 * 関数名
 *		void pB_init(void)
 * 機能
 *	PortBを初期化する
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void pB_init(void)
{
	PBDDR = PBDIR;	//PBﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝｾｯﾄ
}

/************************************************************************
* 関数名
*		void segm(u_char value)
* 機能
*	整数を文字列に変換し7segへ表示する
*	引数	：value: 0..99
*	戻り値	：なし
************************************************************************/
void segm(u_char value )
{
u_char code[3],i,segm;
	sprintf( code,"%02d\n",value );
	for( i=0; i<2; i++ ){
	 	switch( code[i] ){
 			case '0': segm=0x3f; break;
 			case '1': segm=0x06; break;
 			case '2': segm=0x5b; break;
 			case '3': segm=0x4f; break;
 			case '4': segm=0x66; break;
 			case '5': segm=0x6d; break;
 			case '6': segm=0x7d; break;
 			case '7': segm=0x27; break;
 			case '8': segm=0x7f; break;
 			case '9': segm=0x6f; break;
	// 		case  0 : segm=0x00; break;		//消灯
 			default : segm=0x00; break;
 		}
 		if( i )EXT0 = segm;	//右桁
 		else EXT1 = segm;	//左桁
 	}
}

/************************************************************************
* 関数名
*		void sound( u_char value )
* 機能
*	ｻｳﾝﾄﾞﾎﾞｰﾄﾞで指定した曲番号を再生及び停止する
*	引数	：value 曲番号1..5, 0停止
*	戻り値	：なし
************************************************************************/
void sound( u_char value )
{
u_char bit;
	if( value ){			//再生
		switch( value ){	//曲の選択
			case 1: bit = SD11; break;
			case 2: bit = SD12; break;
			case 3: bit = SD13; break;
			case 4: bit = SD14; break;
			case 5: bit = SD15; break;
		}
		PADR &= ~bit;	//対応端子をLO
		sleep_ms( 20 );
		PADR |= bit;	//対応端子をHI
	}else{	//曲の停止
		PADR &= ~STB;	//対応端子をLO
		sleep_ms( 20 );
		PADR |= STB;	//対応端子をHI
	}
}

/************************************************************************
 * 関数名
 *	 	void ena_int(void)
 * 機能
 *	割り込み許可
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void ena_int(void)
{
	#asm	ANDC	#H'7F, CCR	;割り込み許可
}

/************************************************************************
 * 関数名
 *		u_char statsw(void)
 * 機能
 *	ﾀｯﾁSWの状態を読み込む
 *	引数	：なし
 *	戻り値	：1:押された 0:押されていない
 ************************************************************************/
u_char statsw(void)
{
	if( ~P5DR & TS17 )return( ON );	//押されている
		else return( OFF );         //押されていない
}

/************************************************************************
 * 関数名
 *		u_char retnsw(void)
 * 機能
 *	ﾀｯﾁSWの状態を読み込む
 *	引数	：なし
 *	戻り値	：1:押された 0:押されていない
 ************************************************************************/
u_char retnsw(void)
{
	if( ~P5DR & TS18 )return( ON );	//押されている
		else return( OFF );         //押されていない
}

/************************************************************************
 * 関数名
 *		u_char debgsw(void)
 * 機能
 *	ﾀｸﾄｽｲｯﾁの状態を読み込む
 *	引数	：なし
 *	戻り値	：1:押された 0:押されていない
 ************************************************************************/
u_char debgsw(void)
{
	if( ~P8DR & SW1 )return( ON );	//押されている
		else return( OFF );         //押されていない
}

/************************************************************************
 * 関数名
 *		u_char modesw(void)
 * 機能
 *	modeSW(ﾄｸﾞﾙ)の状態を読み込む
 *	引数	：なし
 *	戻り値	：1:押された 0:押されていない
 ************************************************************************/
u_char modesw(void)
{
	if( ~P8DR & SW2 )return( ON );	//押されている
		else return( OFF );         //押されていない
}

/************************************************************************
 * 関数名
 *		void dled(u_char value)
 * 機能
 *	ﾃﾞﾊﾞｯｸﾞLEDへ出力する
 *	引数	：1:点灯 0:消灯
 *	戻り値	：なし
 ************************************************************************/
void dled(u_char value)
{
	if( value )ex2 |= DLED;
	else ex2 &= ~DLED;
	EXT2 = ex2;
}

/************************************************************************
 * 関数名
 *		void dset(u_char pos, u_char val)
 * 機能
 *	指定ﾃﾞｨｽﾌﾟﾚｲへ表示番号を出力する(ﾃﾞｨｽﾌﾟﾚｲﾎﾞｰﾄﾞ74HC273ﾗｯﾁ信号)
 *	引数	：0..15:ﾃﾞｨｽﾌﾟﾚｲ番号 0..7:表示番号
 *	戻り値	：なし
 ************************************************************************/
void dset(u_char pos, u_char val)
{
	porta &= ~SEL2;	//ｸﾘｱ
	port9 &= ~0x30;
	switch(val){	//表示番号bitｾｯﾄ
		case 0: break;
		case 1: port9 |= SEL0; break;
		case 2: port9 |= SEL1; break;
		case 3: port9 |= (SEL0 | SEL1); break;
		case 4: porta |= SEL2; break;
		case 5: port9 |= SEL0; porta |= SEL2; break;
		case 6: port9 |= SEL1; porta |= SEL2; break;
		case 7: port9 |= (SEL0 | SEL1); porta |= SEL2; break;
	}
	P9DR = port9;			//ﾎﾟｰﾄ出力
	PADR = porta;
	if( pos < 8 ){			//1系統
		port4 |= pos;		//posｾｯﾄ
		port4 |= ENA1;		//138G1 HI
		P4DR = port4;		//ｲﾈｰﾌﾞﾙ出力
		sleep_ms( 5 );
		port4 &= ~0x07;		//bitｸﾘｱ
		port4 &= ~ENA1;		//138G1 LO
		P4DR = port4;		//ｸﾘｱ出力
	}else if( pos > 7 && pos < 16 ){
		pos -= 8;			//2系統
		port4 |= (pos << 3);//posｾｯﾄ
		port4 |= ENA2;		//138G1 HI
		P4DR = port4;		//ｲﾈｰﾌﾞﾙ出力
		sleep_ms( 5 );
		port4 &= ~0x38;		//bitｸﾘｱ
		port4 &= ~ENA2;		//138G1 LO
		P4DR = port4;		//ｸﾘｱ出力
	}

}

/************************************************************************
 * 関数名
 *		void dclr(void)
 * 機能
 *	ﾃﾞｨｽﾌﾟﾚｲ表示ｸﾘｱ(74HC273ｸﾘｱ信号)
 *	引数	：なし
 *	戻り値	：なし
 ************************************************************************/
void dclr(void){
	ex2 &= ~DCLR;	
	EXT2 = ex2;		//ｸﾘｱ信号ｲﾈｰﾌﾞﾙ
	sleep_ms( 5 );
	ex2 |= DCLR;	
	EXT2 = ex2;		//ｸﾘｱ信号ﾘﾘｰｽ
}

/************************************************************************
 * 関数名
 *		void sled(u_char value)
 * 機能
 *	右ｽﾀｰﾄLED(GREEN)制御
 *	引数	：1:点灯 0:消灯
 *	戻り値	：なし
 ************************************************************************/
void sled(u_char value){
	if( value )ex2 |= SLED;
	else ex2 &= ~SLED;
	EXT2 = ex2;
}

/************************************************************************
 * 関数名
 *		void rled(u_char value)
 * 機能
 *	左ﾘﾀｰﾝLED(YELLOW)制御
 *	引数	：1:点灯 0:消灯
 *	戻り値	：なし
 ************************************************************************/
void rled(u_char value){
	if( value )ex2 |= RLED;
	else ex2 &= ~RLED;
	EXT2 = ex2;
}

/************************************************************************
 * 関数名
 *		u_char touch( u_char pos )
 * 機能
 *	指定したﾀｯﾁｾﾝｻの状態を返す
 *	引数	：ﾀｯﾁｾﾝｻの位置 0..15
 *	戻り値	：1:ﾀｯﾁされている 0:ﾀｯﾁされていない
 ************************************************************************/
u_char touch( u_char pos ){
u_char now,bit;
	if( pos < 8 ){
		now = ~PBDR;
		switch( pos ){
			case 0: bit=TS0; break;
			case 1: bit=TS1; break;
			case 2: bit=TS2; break;
			case 3: bit=TS3; break;
			case 4: bit=TS4; break;
			case 5: bit=TS5; break;
			case 6: bit=TS6; break;
			case 7: bit=TS7; break;
		}
	}else if( pos > 7 ){
		now = ~P7DR;
		switch( pos ){
			case 8:  bit=TS8; break;
			case 9:  bit=TS9; break;
			case 10: bit=TS10; break;
			case 11: bit=TS11; break;
			case 12: bit=TS12; break;
			case 13: bit=TS13; break;
			case 14: bit=TS14; break;
			case 15: bit=TS15; break;
		}
	}
	if( now & bit )return(1);
	else return(0);
}
/* 《ハードウェア関係》 */
/* タッチパネルの状態を取得
 * 引数：なし
 * 戻り値：0～15 タッチされたマスの番号
 * 　　　　-1 タッチされていない
 */
char touch_get(void){
	dataa = ~PBDR;
	datab = ~P7DR;
	if(dataa){
		switch(dataa){
			case   1: num = 0; break;
			case   2: num = 1; break;
			case   4: num = 2; break;
			case   8: num = 3; break;
			case  16: num = 4; break;
			case  32: num = 5; break;
			case  64: num = 6; break;
			case 128: num = 7; break;
		}
	}
	else if(datab){
		switch(datab){
			case   1: num =  8; break;
			case   2: num =  9; break;
			case   4: num = 10; break;
			case   8: num = 11; break;
			case  16: num = 12; break;
			case  32: num = 13; break;
			case  64: num = 14; break;
			case 128: num = 15; break;
		}
	}
	else num = -1;
	return num;
}

/* 指定したマスにモグラを表示する
 * 引数：0～15
 * 戻り値：なし
 */
void display_mole(u_char position){
	dset(position, 1);
}

/* 指定したマスのモグラを消す
 * 引数：0～15
 * 戻り値：なし
 */
void display_clear_mole(u_char position){
	dset(position, 0);
}

/* モグラを叩いたときの音を鳴らす
 * 引数：なし
 * 戻り値：なし
 */
void sound_hit(void){
	sound(1);
}

/* お手つき音を鳴らす
 * 引数：なし
 * 戻り値：なし
 */
void sound_miss(void){
	sound(2);
}

/* スタート音を鳴らす
 * 引数：なし
 * 戻り値：なし
 */
void sound_start(void){
	sound(3);
}

/* ゲーム終了音を鳴らす
 * 引数：なし
 * 戻り値：なし
 */
void sound_gameover(void){
	sound(4);
}

/* リセット音声を鳴らす
 * 引数：なし
 * 戻り値：なし
 */
void sound_reset(void){
	sound(5);
}

/* 《時間取得》 */
/* tclock変数を利用
 */

/* 《スコア処理》 */
/* 得点を変更する
 * pointに+1→1点加算、-1→1点減点
 * 引数：+1、-1
 * 戻り値：なし
 * 得点は0～99の範囲に制限する
 */
void add_score(u_char point){
  score += point;
  if(score < MIN_SCORE)		//0点未満にならないようにする
      score = MIN_SCORE;
  if(score > MAX_SCORE)		//99点を超えないようにする
      score = MAX_SCORE;
  segm(score);
}
/*
void add_score(u_char point){
  if(num < 0){
  	isReleased = 1;
  	printf("num=%d\n", num);
    }
  if(isReleased == 1)
  		score = score + point;
  //}
  if(score < MIN_SCORE)		//0点未満にならないようにする
      score = MIN_SCORE;
  if(score > MAX_SCORE)		//99点を超えないようにする
      score = MAX_SCORE;
  segm(score);
  isReleased = 0;
}
*/
/*
void add_score(u_char point){
  if(intv < tclock){                //１秒たてば
  		score += point;             //１点か－１点加算
  		if(score < MIN_SCORE)		//0点未満にならないようにする
      		score = MIN_SCORE;
  		if(score > MAX_SCORE)		//99点を超えないようにする
      		score = MAX_SCORE;
      	
  }
  intv = tclock + 1000;             //タイマに１秒加算
  segm(score);
}*/





/* 	《ゲーム初期化》
/* ゲームを初期状態に戻す
 * RESETを押したときにもこの関数を使用する
 * 引数：なし
 * 戻り値：なし
 */
void game_init(void){
	// -----I/Oﾎﾟｰﾄ初期化----- 
	p8_init();		//CS2ｱｻｰﾄ
	pA_init();		//PortA 初期化
	pB_init();		//PortB 初期化
	p4_init();		//Port4 初期化
	p5_init();		//Port5 初期化
	p9_init();		//Port9 初期化

	// -----7seg消灯-----
	EXT0 = ex0;
	EXT1 = ex1;
	// 《ﾓﾆﾀLED》
	EXT2 = ex2;

	// -----ﾀｲﾑﾍﾞｰｽｶｳﾝﾀ初期化-----
	itu0_init();		//ﾀｲﾑﾍﾞｰｽｶｳﾝﾀ用ITU0ｲﾆｼｬﾗｲｽﾞ
	ena_int();			//全割り込み許可
	start_clock();		//ﾀｲﾑﾍﾞｰｽｶｳﾝﾀｽﾀｰﾄ
	sleep_ms( 1000 );	//Arduinoとｻｳﾝﾄﾞﾎﾞｰﾄﾞの起動時間に合わせて調整
	ex2 |= DCLR;	
	EXT2 = ex2;			//ｸﾘｱ信号ﾘﾘｰｽ
	sleep_ms( 10 );
	dclr();
	
	// -----追加-----
  	score = 0;                             //得点を0に戻す
  	time_limit = GAME_TIME;                //制限時間を30秒に戻す
  	active_mole = -1;                      //モグラを表示していない状態にする
  	mole_active = 0;
  	appearance_time = NORMAL_APPEAR_TIME;  //通常のモグラ表示時間に戻す
  	interval_time = INTERVAL_TIME;         //モグラの出現時間を設定
  	dclr();                                //画面を消す
  	segm(score);                           //7セグLEDを0にする
  	game_state = STATE_WAIT;               //ゲーム状態をスタート待ちにする
  	//if(flg_init == 0)
    //	sound_reset();
    flg_init = 0;
    flg_sg = 0;
  	}

/* 	《ゲーム開始》
/* STARTが押されたときにゲームを開始する
 * 引数：なし
 * 戻り値：なし
 */
void game_start(void){
  score = 0;	//得点を0に戻す
  time_limit = GAME_TIME;	//制限時間を30秒に戻す
  active_mole = -1;	//モグラを表示していない状態にする
  mole_active = 0;
  appearance_time = NORMAL_APPEAR_TIME;	//通常のモグラ表示時間に戻す
  interval_time = INTERVAL_TIME;		//モグラの出現時間を設定
  dclr();						//画面を消す
  segm(score);							//7セグLEDを0にする
  game_start_time = tclock;				//ゲーム開始時刻を記録する
                        //この時刻を基準に残り時間を計算する
  last_mole_time = game_start_time;		//最初のモグラが出るまでの
  						//待ち時間の基準時刻を記録する
  game_state = STATE_GAME;				//ゲーム状態をゲーム中にする
  //intv = tclock;                        //tclockタイマ使用準備
  sound_start();                  //音声「スタート…」
  flg_sg = 0;

  }

/* 《モグラ出現》
/* 16マスの中からランダムに１マスを選び、モグラを表示する
 * 引数：なし
 * 戻り値：なし
 */
 void mole_appear(void){
 active_mole = rand() % 16;		//rand() % 16により、0～15の
                                //ランダムな数字を作る
 mole_active = 1;				//モグラ出現中にする
 mole_start_time = tclock;		//モグラが出現した時刻を記録する
            //この時刻からappearance_timeを測定する
 dset(active_mole, 1);				//選んだマスにモグラを表示
 }
 
/* 《モグラ消滅》
/* 現在表示されているモグラを消す
 * 引数：なし
 * 戻り値：なし
 */
 void mole_disappear(void){
 if(mole_active)
 	display_clear_mole(active_mole);	//モグラが出現している場合だけ
 									//表示を消す
 active_mole = -1;					//モグラがいない状態にする
 mole_active = 0;						//同上
 }
 

/* 《立ち上がりエッジ》
/* タッチパネルから一度手を放さないと、
 * 追加の加減点は行わない
 * 引数：なし
 * 戻り値：なし
 */
/*void getIsReleased(void){
	u_char isReleased;
	touch_position = touch_get();
	if(touch_position < 0)
		isReleased = 1;
	if(isReleased){
		touch_process();
		isReleased = 0;
	}
}*/




/* 《タッチ処理》
/* タッチされたか場所を確認し、
 * モグラを叩いたかどうか判定する
 * 引数：なし
 * 戻り値：なし
 */
 /*
 void touch_process(void){
 	//char touch_position;
 	//intv = tclock + 17;
 	touch_position = touch_get(); //タッチされたマス番号を取得する
                                  //0～15	→そのマスがタッチされた
                                  //-1	→タッチされていない
 	if(touch_position < 0)	//タッチされていなければ何もしない
 		return;
 	if(mole_active && touch_position == active_mole){	//モグラが出現していて
	                                                //さらにタッチされた場所が
                                                //モグラの場所と同じならヒット
 		sound_hit();                            //ヒット音
 		//intv = tclock + 10;
 		add_score(1);                           //1点加算
 		mole_disappear;                         //モグラをすぐに消す
 		last_mole_time = tclock;	            //モグラが消えた時刻を記録
                                                //ここから次のモグラまでの
                                                //interval_timeを測定する
 	}
 	else{                               //モグラがいない場所をタッチしたら
                                        //お手つきとして1点減点する
 		sound_miss();
 		add_score(-1);
	} 
}*/

void touch_process(void){
 	//u_char isReleased;
 	touch_position = touch_get(); //タッチされたマス番号を取得する
                                  //0～15	→そのマスがタッチされた
                                  //-1	→タッチされていない
 	if(touch_position < 0){	//タッチされていなければフラグを１にするだけ
 		isReleased = 1;
 		return;
 	}
 	if(isReleased == 1 && mole_active && touch_position == active_mole){	
 	//フラグが１で
 	//モグラが出現していて
 	//さらにタッチされた場所がモグラの場所と同じならヒット
 		sound_hit();                            //ヒット音
  		add_score(1);                           //1点加算
 		mole_disappear;                         //モグラをすぐに消す
 		last_mole_time = tclock;	            //モグラが消えた時刻を記録
                                                //ここから次のモグラまでの
                                                //interval_timeを測定する
 	}
 	else if(isReleased){                //モグラがいない場所をタッチしたら
                                        //お手つきとして1点減点する
 		sound_miss();
 		add_score(-1);
	} 
	isReleased = 0;                    //フラグを0にする
}
 
 
/* 《残り時間更新》
/* ゲーム開始からの経過時間を計算し、
 * 残り時間を更新する
 * 引数：なし
 * 戻り値：なし
 */
 void time_update(void){
 	//unsigned long elapsed;	
 	elapsed = tclock - game_start_time;	//ゲーム開始から現在までの経過時間を
                             //ミリ秒で取得
 	if(elapsed /1000 >= GAME_TIME)		//30秒経過した場合は0秒にする
 		time_limit = 0;
 	else
 		time_limit = GAME_TIME - elapsed / 1000;	//残り時間を求める
 }
 
/* 《難易度調整》
/* 残り時間に応じてモグラの表示時間を変更する
 * 残り10秒以下：500ms
 * それ以外　　：1000ms
 * 終盤になるほどモグラがすぐ消えるためゲームの難易度が上がる
 * 引数：なし
 * 戻り値：なし
 */
 void difficulty_update(void){
 	if(time_limit <= 10)
 		appearance_time = FAST_APPEAR_TIME;
 	else
 		appearance_time = NORMAL_APPEAR_TIME;
 }
 
/* 《モグラ処理》
/* モグラの出現・消滅・次のモグラ出現を管理する
 * 引数：なし
 * 戻り値：なし
 */
void mole_process(void){
	//unsigned long nowtime;
	nowtime = tclock;										//現在時刻を取得
	if(mole_active){									//モグラが現在出現している場合
		if(nowtime - mole_start_time >= appearance_time){//表示時間を超えたら
		mole_disappear();			//時間切れなのでモグラを消す
		last_mole_time = nowtime;	//消えた時刻を記録
		}
	}
	else{											//モグラがいない場合、
		if(nowtime - last_mole_time >= interval_time){//前回消えた時刻から
                                              //interval_timeが経過したか確認													
			mole_appear();                    //次のモグラを出現させる
		}
	}
}
 
/* 《待機中の処理》
/* STATE_WAITのときに実行される
 * STARTが押されるまでゲームを開始しない
 * 引数：なし
 * 戻り値：なし
 */
void wait_process(void){		//RESETが押されたら初期状態に戻す
 	if(flg_init == 0)
	 	sound_reset();
 	if(retnsw())
 	    game_init();
	if(statsw())		//STARTが押されたらゲーム開始
 		game_start();
 	flg_init = 1;
}
 
/* 《ゲーム中の処理》
 * STATE_GAMEのときに実行される
 * ゲーム中に必要な処理をまとめている
 * 引数：なし
 * 戻り値：なし
 */
void game_process(void){
	time_update();					//残り時間を更新
	touch_process();				//タッチされた場所を確認
	mole_process();					//モグラの出現・消滅を処理
	difficulty_update();			//残り時間に応じて難易度を変更
	if(time_limit <= 0){			//残り時間が0になったらゲーム終了
		mole_disappear();           //ゲーム終了時にモグラを消す
        game_state = STATE_GAMEOVER;//ゲームオーバー状態へ移行

	}
}

/* 《ゲームオーバー処理》
 * STATE_GAMEOVERのときに実行される
 * 最終スコアを表示したままSTARTまたはRESETを待つ
 * 引数：なし
 * 戻り値：なし
 */
void gameover_process(void){
	//printf("flg_sg=%d\n", flg_sg);
	if(flg_sg == 0)
		sound_gameover();       //ゲーム終了音
	segm(score);				//最終スコアを7セグLEDに表示
	if(retnsw())				//RESETが押されたら、
		game_init();			//待機状態へ
	if(statsw())				//STARTが押されたら、
		game_start();			//新しいゲームを開始する
	flg_sg = 1;                 //フラグにより終了音は１回のみ
}




/************************************************************************
 * 関数名
 *	void main(void)
 * 機能
 *	MAINプログラム
 ************************************************************************/
int main(void){
	srand(time(NULL));	//乱数の初期化
                        //これを行うことで、ゲームを開始するたびに
                        //モグラの出現場所が変わる
	game_init();        //ゲームを初期状態にする
	while(1){
		switch(game_state){
			case STATE_WAIT:			//スタート待ち
				wait_process();
				break;
			case STATE_GAME:			//ゲーム中
				game_process();
				break;
			case STATE_GAMEOVER:		//ゲーム終了
				gameover_process();
				break;
		}
	}
	return 0;
}
/*
u_char 	devs1[16]={ 0 ,1 ,2 ,3 ,4 ,5 ,6 ,7 ,8 ,9 ,10,11,12,13,14,15 },//表示位置
	data1[16]={ 1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1  },//表示ﾃﾞｰﾀ
	//devs2[16]={ NA,2 ,NA,NA,NA,6 ,NA,NA,9 ,NA,NA,12,NA,NA,NA,NA },//表示位置
	//data2[16]={ 0 ,2 ,0 ,0 ,0 ,1 ,0 ,0 ,4 ,0 ,0 ,5 ,0 ,0 ,0 ,0  },//表示ﾃﾞｰﾀ
	dcnt=0,scnt=0;

u_long timer,tims;
// I/Oﾎﾟｰﾄ初期化

	p8_init();		//CS2ｱｻｰﾄ

	pA_init();		//PortA 初期化
	pB_init();		//PortB 初期化
	p4_init();		//Port4 初期化
	p5_init();		//Port5 初期化
	p9_init();		//Port9 初期化
	//7seg消灯
	EXT0 = ex0;
	EXT1 = ex1;
	//ﾓﾆﾀLED
	EXT2 = ex2;

// ﾀｲﾑﾍﾞｰｽｶｳﾝﾀ初期化
	itu0_init();		//ﾀｲﾑﾍﾞｰｽｶｳﾝﾀ用ITU0ｲﾆｼｬﾗｲｽﾞ
	ena_int();			//全割り込み許可
	start_clock();		//ﾀｲﾑﾍﾞｰｽｶｳﾝﾀｽﾀｰﾄ
	sleep_ms( 1000 );	//Arduinoとｻｳﾝﾄﾞﾎﾞｰﾄﾞの起動時間に合わせて調整
	ex2 |= DCLR;	
	EXT2 = ex2;			//ｸﾘｱ信号ﾘﾘｰｽ
	sleep_ms( 10 );
	dclr();
	/*
	while(1){
		printf("PBDR=%x\n", ~PBDR );
		printf("P7DR=%x\n\n", ~P7DR );
		sleep_ms( 1000 );
	}
*/
/*
	while(1){
		timer = tclock;
		//printf("timer=%ld\n", timer);
		printf("tclock=%ld\n", tclock);
		//printf("P7DR=%x\n\n", ~P7DR );
		sleep_ms( 1000 );
	}*/
	/*
	while(1){
		printf("~PBDR=%x\n", ~PBDR );
		printf("~P7DR=%x\n", ~P7DR );
		//sleep_ms( 1000 );
	//}
	*/
	//score = 0;
	/*
	while(1){
		add_score(1);
		//printf("~PBDR=%x\n", ~PBDR );
		//printf("~P7DR=%x\n", ~P7DR );
		sleep_ms( 1000 );
	}*/
	//game_start;
	/*
		while(1){
		//game_start();
		printf("tclock=%ld\n", tclock);
		time_update();
		difficulty_update();
		printf("tclock=%d\n", tclock);
		printf("game_start_time=%d\n", game_start_time);
		printf("elapsed=%d\n", elapsed);
		printf("appearance_time=%d\n\n", appearance_time);
		sleep_ms( 1000 );
	}*/
	/*
	while(1){
		mole_appear();
		sleep_ms( 1000 );
		//mole_disappear();
		difficulty_update();
		mole_process();
		printf("nowtime=%ld\n", nowtime);
		printf("tclock=%ld\n", tclock);
		printf("mole_active=%d\n", mole_active);
		printf("mole_start_time=%ld\n", mole_start_time);
		printf("appearance_time=%d\n", appearance_time);
		printf("last_mole_time=%ld\n", last_mole_time);
		printf("interval_time=%d\n\n", interval_time);
		sleep_ms( 1000 );
	}*/
	
	/*while(1){
		wait_process();
		printf("game_state=%d\n", game_state);
		//printf("~P7DR=%x\n", ~P7DR );
		sleep_ms( 1000 );
	}*/
	/*
	while(1){
		game_process();
		printf("time_limit=%d\n", time_limit);
		printf("game_state=%d\n", game_state);
		gameover_process();
		sleep_ms( 1000 );
	}*/
	/*
	while(1){
		game_start();
		printf("time_limit=%d\n", time_limit);
		//printf("~P7DR=%x\n", ~P7DR );
		sleep_ms( 1000 );
	}*/
	//char touch_position;
	/*
	while(1){
		//u_char touch_position;
		mole_appear();
		sleep_ms(1000);
		touch_process();
		printf("touch_position=%d\n", touch_position);
		mole_disappear();
		
		
		//sleep_ms(1000);
		mole_disappear();
		printf("mole_start_time=%d\n", mole_start_time);
		//printf("num=%x\n", num);
		//printf("dataa=%d\n", dataa);
		//printf("dataa=%x\n", dataa);
		//printf("datab=%d\n", datab);
		//printf("datab=%x\n\n", datab);
		sleep_ms( 1000 );
	}*/
	/*
	while(1){
		position = 3;
		display_mole(position);
	}
	*/
	/*while(1){
		//value = 1;
		sound_miss();
	}*/
	//debug
	/*
	while(1){
		dled( touch(11) );
	}*/
	/*while( 1 ){
		sled( statsw() );
		rled( retnsw() );
	}*/
	/*
	while( 1 ){
		if( statsw() ){
			sound(4);
			while( statsw() );
			sleep_ms( 100 );
		}else if( retnsw() ){
			sound(0);
			while( retnsw() );
			sleep_ms( 100 );
		}
	}*/
	/*while( 1 ){
		printf( "P7=%x\n", P7DR );
		sleep_ms( 1000 );
	}*/
	//sample
	/*
	segm( scnt );
	timer = tclock + 500;
	tims = tclock + 300;
	*/
	/*while(1){
		dled( touch(0) );	//表示ﾀｯﾁ
		sled( statsw() );	//ｽﾀｰﾄﾀｯﾁ
		rled( retnsw() );	//ﾘﾀｰﾝﾀｯﾁ
		//表示制御
		if( timer < tclock ){
			dclr();		//全表示ｸﾘｱ
			dset( devs1[dcnt], data1[dcnt] );	//ｷｬﾗｸﾀ表示1
			//dset( devs2[dcnt], data2[dcnt] );	//ｷｬﾗｸﾀ表示2
			if( dcnt == 15 )dcnt = 0;		//表示ｶｳﾝﾀｸﾘｱ
			else dcnt++;					//表示ｶｳﾝﾀｱｯﾌﾟ
			timer = tclock + 1000;			//ﾀｲﾏｾｯﾄ
		}
		position = 3;
		display_clear_mole(position);
		//7seg制御
		if( tims < tclock ){				
			segm( scnt );					//7seg出力
			if( scnt == 99 )scnt = 0;		//7segｶｳﾝﾀｸﾘｱ
			else scnt++;					//7segｶｳﾝﾀｱｯﾌﾟ
			tims = tclock + 3000;			//ﾀｲﾏｾｯﾄ
		}
	}
	*/


