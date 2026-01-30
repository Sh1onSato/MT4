#include"Calculation.h"
#include <Novice.h>
#include <cmath>
#include <numbers>
#include <algorithm>
#include<imgui.h>
#include <iostream>


const char kWindowTitle[] = "LE2D_12_サトウ_シオン";


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	Calculation* calculation = new Calculation();

	Quaternion q1 = { 2.0f, 3.0f, 4.0f, 1.0f };
	Quaternion q2 = { 1.0f, 3.0f, 5.0f, 2.0f };
	Quaternion identity = calculation->IdentityQuaternion();
	Quaternion conj = calculation->Conjugate(q1);
	Quaternion inv = calculation->Inverse(q1);
	Quaternion normal = calculation->Normalize(q1);
	Quaternion mul1 = calculation->Multiply(q2, q1);
	Quaternion mul2 = calculation->Multiply(q1, q2);
	float norm = calculation->Norm(q1);
	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
	
		


		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		calculation->QuaternionScreenPrintf(0, 0, identity,"Identity");
		calculation->QuaternionScreenPrintf(0, calculation->kRowHeight * 5, conj, "Conjugate");
		calculation->QuaternionScreenPrintf(0, calculation->kRowHeight * 10, inv, "Inverse");
		calculation->QuaternionScreenPrintf(0, calculation->kRowHeight * 15, normal, "Nomalize");
		calculation->QuaternionScreenPrintf(0, calculation->kRowHeight * 20, mul1, "Multiply1");
		calculation->QuaternionScreenPrintf(0, calculation->kRowHeight * 25, mul2, "Multiply2");
		Novice::ScreenPrintf(0, calculation->kRowHeight * 30, "Norm:%.03f", norm);
		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}