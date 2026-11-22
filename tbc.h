/*
 サンプルプログラムフォルダ名：IORW2
 サンプルプログラムファイル名：tbc.h
 
 このプログラムの概要：
  このプログラムはタイムベースカウンタライブラリ(ヘッダファイル)です。
  ITU0コンペアマッチ割り込みにより1msタイマを作っています。
  動作マイコン:H8/3048F-ONE(HD64F3048BF25V)
  動作周波数：25MHz

 使用上注意事項：
　このサンプルプログラムは学習の目的にのみ使用可能です。
　従って製品等への流用、及び無断転記はお断り致します。
　また、プログラム不具合などによる物品の破損等不利益が発生した場合、
　ロジックテクノロジは一切の責任を負いかねますので、ご了承お願い致します。
　
  Copyright(C)2011 by Logictechnology.

 */
//ITU0ﾚｼﾞｽﾀｱﾄﾞﾚｽ
#define	TSTR		(*((u_char *)0xffff60))	//TSTRｱﾄﾞﾚｽ
#define	T0_TCR		(*((u_char *)0xffff64))	//TCR0ｱﾄﾞﾚｽ
#define	T0_TIOR		(*((u_char *)0xffff65))	//TIOR0ｱﾄﾞﾚｽ
#define	T0_TIER		(*((u_char *)0xffff66))	//TIER0ｱﾄﾞﾚｽ
#define	T0_TSR		(*((u_char *)0xffff67))	//TSR0ｱﾄﾞﾚｽ
#define	T0_TCNTH	(*((u_char *)0xffff68))	//TCNT0Hｱﾄﾞﾚｽ
#define	T0_TCNTL	(*((u_char *)0xffff69))	//TCNT0Lｱﾄﾞﾚｽ
#define	T0_GRA		(*((u_int *)0xffff6A))	//GRA0ｱﾄﾞﾚｽ ﾜｰﾄﾞｱｸｾｽ

//ITU0ﾚｼﾞｽﾀ設定値
#define	T0_SET		0x23	//ｸﾘｱ要因:GRAのｺﾝﾍﾟｱﾏｯﾁでTCNTｸﾘｱ
							//ﾌﾟﾘｽｹｰﾗ:内部ｸﾛｯｸ25MHz/8
#define	T0_IO		0x00	//ｺﾝﾍﾟｱﾏｯﾁによる端子出力禁止
#define	T0_GRAHL	3125	//GRA0の値1msでTCNTとｺﾝﾍﾟｱﾏｯﾁ　0.001s/(1/(25MHz/8))=3125
#define	T0_INT		0x01	//IMFAﾌﾗｸﾞによる割り込み要求を許可
#define T0_STR		0x01	//ITU0ｽﾀｰﾄﾋﾞｯﾄ

