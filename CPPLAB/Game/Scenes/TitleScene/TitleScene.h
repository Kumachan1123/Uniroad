/*
*		@file    TitleScene.h
*		@brief   タイトルシーンクラス
*		@details タイトル画面の表示と入力処理を行う。
*/
#ifndef TITLE_SCENE_H
#define TITLE_SCENE_H
#include "Game/SceneManager/IScene.h"
// 前方宣言
namespace mylib
{
	class DebugCamera;
}
class TPCamera;
class ImageBase;
class ButtonBase;
// ゲームづくりのリハビリ用シーンクラス
class TitleScene : public IScene
{
public:
	// アクセサ
	// ステージ番号を取得する（リハビリシーンは固定値0）
	int GetStageNumber() const override { return 0; }
	// ステージ番号を設定する（現在は未使用）
	void SetStageNumber(int stageNumber) override { stageNumber; }
public:
	// public関数
	// コンストラクタ
	TitleScene(IScene::SceneID sceneID);
	// デストラクタ
	~TitleScene() override;
	// 初期化
	void Initialize() override;
	// 更新
	void Update(float elapsedTime) override;
	// 描画
	void Render() override;
	// 終了
	void Finalize() override;
	// シーンIDを取得する
	IScene::SceneID GetNextSceneID() const override;

private:
	// private関数
	// カメラに関する設定をする
	void CreateCamera();
private:
	// private定数
	// 視野角(FOV)の角度（デグリー）
	static constexpr float FOV = 60.0f;
private:
	// privateメンバ変数
	// 次のシーンID
	IScene::SceneID m_nextSceneID;
	// 三人称カメラ
	std::unique_ptr<TPCamera> m_pTPCamera;
	// デバッグカメラ
	std::unique_ptr<mylib::DebugCamera> m_debugCamera;
	// シーンチェンジフラグ
	bool m_isChangeScene;
	// 射影行列
	DirectX::SimpleMath::Matrix m_projection;
	// ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	// 経過時間
	float m_time;
	// ボタン
	std::unique_ptr<ImageBase> m_pImage;
	std::unique_ptr<ButtonBase> m_pButton;

};
#endif // !TITLE_SCENE_H