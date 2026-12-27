/*
*	@file ButtonBase.h
*	@brief ボタンベースクラス
*/
#pragma once
#include "KumachiLib/Rect/Rect.h"
#include "Game/Interface/IButton.h"
#include "KumachiLib/ShaderBuffer/ShaderBuffer.h"
class Button;
class Animation;
// ボタンベースクラス
class ButtonBase : public IButton
{
public:
	// アクセサ
	// ボタンが押されたかどうかを取得
	bool IsPressed() const override { return m_isPressed; }
	// ボタンが押されたかどうかを設定
	void SetPressed(bool isPressed) override { m_isPressed = isPressed; }
	// 位置を取得
	const DirectX::SimpleMath::Vector2& GetPosition() const override { return m_position; }
	// 位置を設定
	void SetPosition(const DirectX::SimpleMath::Vector2& position) override { m_position = position; }
	// サイズを取得
	const DirectX::SimpleMath::Vector2& GetSize() const override { return m_size; }
	// サイズを設定
	void SetSize(const DirectX::SimpleMath::Vector2& size) override { m_size = size; }
		// このクラスが有効かどうかを取得
	bool IsEnable() const { return m_enable; }
	// このクラスが有効かどうかを設定
	void SetEnable(bool enable) { m_enable = enable; }
	// アニメーションを進める
	void AdvanceAnimation();
public:
	// public関数
	// コンストラクタ
	ButtonBase();
	// デストラクタ
	~ButtonBase();
	// 初期化
	void Initialize(int width, int height)override;
	// 更新
	void Update(float elapsedTime)override;
	// 画像を表示
	void Render()override;
private:
	// private関数
	// アニメーションシーケンスを作成
	void CreateAnimationSequence();
	// 定数バッファを更新
	void UpdateConstantBuffer()override;
private:
	// private定数
	// 表示位置(画像の中心位置が子の座標に来る...はず）
	static constexpr DirectX::SimpleMath::Vector2 POSITION = { 0.5f, 0.5f };
	// 表示サイズ
	static constexpr DirectX::SimpleMath::Vector2 SIZE = { 0.5f,0.5f };
	// 拡大にかける秒数
	static constexpr float ENLARGE_DURATION = 0.5f;
	// 待機時間
	static constexpr float WAIT_DURATION = 2.0f;
	// 縮小・移動にかける秒数
	static constexpr float SHRINK_MOVE_DURATION = 0.5f;
	// 退出アニメ時間
	static constexpr float EXIT_MOVE_DURATION = 0.5f;
	// 画面中央
	static constexpr   DirectX::SimpleMath::Vector2 CENTER_POS = { 0.5f, 0.5f };
	// 拡大時サイズ
	static constexpr   DirectX::SimpleMath::Vector2 ENLARGE_SIZE = { 0.5f, 0.5f };
	// 退出時オフセット
	static constexpr   DirectX::SimpleMath::Vector2 EXIT_OFFSET = { -1.5f, 0.0f };
	// ホバー時の拡大率を定義
	static constexpr float SCALE_ON = 1.125f;
	// ホバーしていないときの拡大率を定義
	static constexpr float SCALE_OFF = 1.0f;
	// 補間係数
	static constexpr float SCALE_SPEED = 8.0f;
private:
	// private変数
	// 共通リソース 
	CommonResources* m_pCommonResources;
	// ボタン
	std::unique_ptr<Button> m_pButton;
	// アニメーション
	std::unique_ptr<Animation> m_pAnimation;
	// ボタンの矩形
	Rect m_buttonRect;
	// 定数バッファ
	SpriteSheetBuffer m_spriteSheetBuffer;
	// 座標
	DirectX::SimpleMath::Vector2 m_position;
	// サイズ
	DirectX::SimpleMath::Vector2 m_size;
	// 画像の行数
	int m_frameRow;
	// 画像の列数
	int m_frameCol;
	// 当たり判定
	bool m_isHit;
	// 前フレームの当たり判定
	bool m_prevIsHit;
	// 押されたボタンの番号
	int m_pressedButtonIndex;
	// ボタンが押されたフラグ
	bool m_isPressed;
	// 各ボタンのホバー時の拡大率
	float m_hoverScale;
	// ゲームクリアか
	bool m_gameClear;
	// ゲームオーバーか
	bool m_gameOver;
	// 今のステージ番号
	int m_stageNum;
	// このクラスが有効かどうか
	bool m_enable;
};