//-----------------------------------------------------------------------------//
//
// @File：CharacterState.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/17
//
// キャラクターの状態の管理するヘッダー
// 
//-----------------------------------------------------------------------------//
#pragma once
class Message
{
public:
	//キャラクターの状態
	enum MessageID
	{
		PLAYER_IDLING,          //プレイヤーの待機
		PLAYER_RUNNING,         //プレイヤーの歩く
		PLAYER_RIGHTWALK,       //プレイヤーの右に歩く
		PLAYER_LEFTWALK,	    //プレイヤーの左に歩く
		PLAYER_BACKWALK,	    //プレイヤーの後ろに歩く
		PLAYER_BLOCK,		    //プレイヤーの防御
		PLAYER_LIGHTATTACK1,    //プレイヤーの殴る1
		PLAYER_LIGHTATTACK2,    //プレイヤーの殴る2
		PLAYER_SMASH,	        //プレイヤーの蹴る
		PLAYER_HEAVYATTACK,     //プレイヤーの強攻撃
		PLAYER_STUNDUP,         //プレイヤーの立ち上がる
		PLAYER_DOWN,            //プレイヤーの倒れる
		PLAYER_BACKSTEP,        //プレイヤーの避ける
		PLAYER_HITREACTION,     //プレイヤーの攻撃を受けたときのアニメーション
		PLAYER_SIDEHITREACTION, //プレイヤーのとこから攻撃を受けたときのアニメーション
		PLAYER_PARRY,           //プレイヤーの攻撃が当たった瞬間にガードをしたときにパリィをするアニメーション
		PLAYER_PARRYREACTION,   //プレイヤーの攻撃が当たった瞬間にガードをしたときにパリィされたアニメーション

		ENEMY_IDLING,          //敵の待機
		ENEMY_RUNNING,         //敵の歩く
		ENEMY_RIGHTWALK,       //敵の右に歩く
		ENEMY_LEFTWALK,	       //敵の左に歩く
		ENEMY_BACKWALK,	       //敵の後ろに歩く
		ENEMY_BLOCK,		   //敵の防御
		ENEMY_LIGHTATTACK1,	   //敵の殴る1
		ENEMY_LIGHTATTACK2,	   //敵の殴る2
		ENEMY_SMASH,		   //敵の蹴る
		ENEMY_HEAVYATTACK,     //敵の強攻撃
		ENEMY_STUNDUP,         //敵の立ち上がる
		ENEMY_DOWN,            //敵の倒れる
		ENEMY_BACKSTEP,        //敵の避ける
		ENEMY_HITREACTION,     //敵の攻撃を受けたときのアニメーション
		ENEMY_SIDEHITREACTION, //敵のとこから攻撃を受けたときのアニメーション
		ENEMY_PARRY,           //敵の攻撃が当たった瞬間にガードをしたときにパリィをするアニメーション
		ENEMY_PARRYREACTION,   //敵の攻撃が当たった瞬間にガードをしたときにパリィされたアニメーション

		SE_LightAttack_HIT,  //パンチが当たったときのSE
		SE_LightAttack2_HIT, //パンチが当たったときのSE
		SE_SMASH_HIT,        //キックが当たったときのSE
		SE_HEAVYATTACK_HIT,  //キックが当たったときのSE
		SE_BLOCK,            //ガードしたときの音
		SE_PARRY             //パリィに成功したときの音
	};
};
