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

	Quaternion rotation0 = calculation->MakeRotateAxisAngleQuaternion((Vector3{ 0.71f,0.71f,0.0f }), 0.3f);
	Quaternion rotation1 = calculation->MakeRotateAxisAngleQuaternion((Vector3{ 0.71f,0.0f,0.71f }), 3.141592f);

	Quaternion interpolate0 = calculation->Slerp(rotation0, rotation1, 0.0f);
	Quaternion interpolate1 = calculation->Slerp(rotation0, rotation1, 0.3f);
	Quaternion interpolate2 = calculation->Slerp(rotation0, rotation1, 0.5f);
	Quaternion interpolate3 = calculation->Slerp(rotation0, rotation1, 0.7f);
	Quaternion interpolate4 = calculation->Slerp(rotation0, rotation1, 1.0f);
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
		calculation->QuaternionScreenPrintf(0, 0, interpolate0,":interpolate0, Slerp(q0, q1, 0.0f)");
		calculation->QuaternionScreenPrintf(0, 20, interpolate1, ":interpolate1, Slerp(q0, q1, 0.3f)");
		calculation->QuaternionScreenPrintf(0, 40, interpolate2, ":interpolate2, Slerp(q0, q1, 0.5f)");
		calculation->QuaternionScreenPrintf(0, 60, interpolate3, ":interpolate3, Slerp(q0, q1, 0.7f)");
		calculation->QuaternionScreenPrintf(0, 80, interpolate4, ":interpolate4, Slerp(q0, q1, 1.0f)");
		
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