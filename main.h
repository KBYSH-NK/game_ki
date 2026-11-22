/*
	ヘッダファイル
*/
 
//Port8(CS2)
#define	P8DDR	(*((unsigned char *)0xffffcd))	//ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝﾚｼﾞｽﾀ
#define	P8DR	(*((unsigned char *)0xffffcf))	//ﾃﾞｰﾀﾚｼﾞｽﾀ
#define CS2	0x04	//CS2ｱｻｰﾄ
#define CS	0x0c	//CS1,CS2ｱｻｰﾄ
#define P8DIR	0x00
#define SW1	0x01	//ﾀｸﾄSW
#define SW2	0x02	//ﾄｸﾞﾙSW

//PortA
#define	PADDR	(*((unsigned char *)0xffffd1))	//ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝﾚｼﾞｽﾀ
#define	PADR	(*((unsigned char *)0xffffd3))	//ﾃﾞｰﾀﾚｼﾞｽﾀ
#define PADIR	0x7f	//IO設定
#define SD11	0x01	//ｻｳﾝﾄﾞﾎﾞｰﾄﾞ1曲目
#define SD12	0x02	//ｻｳﾝﾄﾞﾎﾞｰﾄﾞ2曲目
#define SEL2	0x04	//表示ｾﾚｸﾄ2
#define SD13	0x08	//ｻｳﾝﾄﾞﾎﾞｰﾄﾞ3曲目
#define SD14	0x10	//ｻｳﾝﾄﾞﾎﾞｰﾄﾞ4曲目
#define SD15	0x20	//ｻｳﾝﾄﾞﾎﾞｰﾄﾞ5曲目
#define STB		0x40	//ｻｳﾝﾄﾞﾎﾞｰﾄﾞ曲停止

//Port4
#define	P4DDR	(*((unsigned char *)0xffffc5))	//P4ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝﾚｼﾞｽﾀ
#define	P4DR	(*((unsigned char *)0xffffc7))	//P4ﾃﾞｰﾀﾚｼﾞｽﾀ
#define P4DIR	0xff
#define CK10	0x01	//ｸﾛｯｸｾﾚｸﾄ1系統0 74HC138_A入力
#define CK11	0x02	//ｸﾛｯｸｾﾚｸﾄ1系統1 74HC138_B入力
#define CK12	0x04	//ｸﾛｯｸｾﾚｸﾄ1系統2 74HC138_C入力
#define CK20	0x08	//ｸﾛｯｸｾﾚｸﾄ2系統0 74HC138_A入力
#define CK21	0x10	//ｸﾛｯｸｾﾚｸﾄ2系統1 74HC138_B入力
#define CK22	0x20	//ｸﾛｯｸｾﾚｸﾄ2系統2 74HC138_C入力
#define ENA1	0x40	//ｸﾛｯｸｾﾚｸﾄ1系統74HC138出力ｲﾈｰﾌﾞﾙ
#define ENA2	0x80	//ｸﾛｯｸｾﾚｸﾄ2系統74HC138出力ｲﾈｰﾌﾞﾙ


//Port5
#define	P5DDR	(*((unsigned char *)0xffffc8))	//ﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝﾚｼﾞｽﾀ
#define	P5DR	(*((unsigned char *)0xffffca))	//ﾃﾞｰﾀﾚｼﾞｽﾀ
#define	P5PCR	(*((unsigned char *)0xffffdb))	//ﾌﾟﾙｱｯﾌﾟｺﾝﾄﾛｰﾙﾚｼﾞｽﾀ
#define P5DIR	0x01	//LSBはｱﾄﾞﾚｽA16出力
#define TS18	0x02	//ｽﾀｰﾄSW
#define TS17	0x04	//復帰SW

//Port7
#define	P7DR	(*((unsigned char *)0xffffce))	//ﾃﾞｰﾀﾚｼﾞｽﾀ
#define TS8		0x01	//ﾀｯﾁｾﾝｻ8(ﾃﾞｨｽﾌﾟﾚｲ8)
#define TS9		0x02	//ﾀｯﾁｾﾝｻ9(ﾃﾞｨｽﾌﾟﾚｲ9)
#define TS10	0x04	//ﾀｯﾁｾﾝｻ10(ﾃﾞｨｽﾌﾟﾚｲ10)
#define TS11	0x08	//ﾀｯﾁｾﾝｻ11(ﾃﾞｨｽﾌﾟﾚｲ11)
#define TS12	0x10	//ﾀｯﾁｾﾝｻ12(ﾃﾞｨｽﾌﾟﾚｲ12)
#define TS13	0x20	//ﾀｯﾁｾﾝｻ13(ﾃﾞｨｽﾌﾟﾚｲ13)
#define TS14	0x40	//ﾀｯﾁｾﾝｻ14(ﾃﾞｨｽﾌﾟﾚｲ14)
#define TS15	0x80	//ﾀｯﾁｾﾝｻ15(ﾃﾞｨｽﾌﾟﾚｲ15)

//Port9
#define	P9DDR	(*((unsigned char *)0xffffd0))	//P9DDRｱﾄﾞﾚｽ
#define	P9DR	(*((unsigned char *)0xffffd2))	//P9DRｱﾄﾞﾚｽ
#define P9DIR	0x30	//P9DDRｾｯﾄ
#define SEL0	0x10	//表示ｾﾚｸﾄ0→74HC74ﾗｯﾁﾃﾞｰﾀ
#define SEL1	0x20	//表示ｾﾚｸﾄ1→74HC74ﾗｯﾁﾃﾞｰﾀ

//PortB
#define	PBDDR	(*((unsigned char *)0xffffd4))	//PBﾃﾞｰﾀﾃﾞｨﾚｸｼｮﾝﾚｼﾞｽﾀ
#define	PBDR	(*((unsigned char *)0xffffd6))	//PBﾃﾞｰﾀﾚｼﾞｽﾀ
#define PBDIR	0x00
#define TS0		0x01	//ﾀｯﾁｾﾝｻ1(ﾃﾞｨｽﾌﾟﾚｲ1)
#define TS1		0x02	//ﾀｯﾁｾﾝｻ2(ﾃﾞｨｽﾌﾟﾚｲ2)
#define TS2		0x04	//ﾀｯﾁｾﾝｻ3(ﾃﾞｨｽﾌﾟﾚｲ3)
#define TS3		0x08	//ﾀｯﾁｾﾝｻ4(ﾃﾞｨｽﾌﾟﾚｲ4)
#define TS4		0x10	//ﾀｯﾁｾﾝｻ5(ﾃﾞｨｽﾌﾟﾚｲ5)
#define TS5		0x20	//ﾀｯﾁｾﾝｻ6(ﾃﾞｨｽﾌﾟﾚｲ6)
#define TS6		0x40	//ﾀｯﾁｾﾝｻ7(ﾃﾞｨｽﾌﾟﾚｲ7)
#define TS7		0x80	//ﾀｯﾁｾﾝｻ8(ﾃﾞｨｽﾌﾟﾚｲ8)

//外部拡張I/O
#define	EXT0	(*((unsigned char *)0x400000))	//7seg2桁1桁目(右)
#define	EXT1	(*((unsigned char *)0x400001))	//7seg2桁2桁目
#define	EXT2	(*((unsigned char *)0x400002))	//LED
#define DLED	0x01	//ﾃﾞﾊﾞｯｸﾞ用LED赤
#define SLED	0x02	//ｽﾀｰﾄLED(ﾀｯﾁｾﾝｻ横)
#define RLED	0x04	//復帰LED(ﾀｯﾁｾﾝｻ横)
#define DCLR	0x08	//ﾃﾞｨｽﾌﾟﾚｲｸﾘｱCLR

#define	ON		1
#define	OFF		0
#define	HI		1
#define	LOW		0
#define CLR		255
//ﾓｰﾄﾞ
#define RADY	0
#define GAME	1
#define ENDI	2
#define FAIL	3
#define NA		16
