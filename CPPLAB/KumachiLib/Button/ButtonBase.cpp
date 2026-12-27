#include "pch.h"
#include "ButtonBase.h"
// 自作ヘッダーファイル
#include "Game/Screen/Screen.h"
#include <Libraries\MyLib\InputManager.h>
#include "KumachiLib/Easing/Easing.h"
#include "KumachiLib/Animaiton/Animation.h"
#include "Button.h"
#include "Game/MyResources/MyResources.h"
#include "KumachiLib/math/KumachiLib.h"

ButtonBase::ButtonBase()
	: m_pButton(std::make_unique<Button>()) // リトライ/次のステージへ進むボタン
	, m_pAnimation(std::make_unique<Animation>()) // アニメーションへのポインタ
	, m_isPressed(false) // ボタンが押されたかどうか
	, m_isHit(false) // 当たり判定フラグ
	, m_prevIsHit(false) // 前フレームの当たり判定フラグ
	, m_enable(true) // このクラスが有効かどうか
	, m_position(DirectX::SimpleMath::Vector2(0.5f, 0.5f)) // ボタンの位置
	, m_size(DirectX::SimpleMath::Vector2(0.2f, 0.1f)) // ボタンのサイズ
	, m_frameRow(1) // 画像の行数
	, m_frameCol(1) // 画像の列数
{}

ButtonBase::~ButtonBase()
{}

void ButtonBase::Initialize(int width, int height)
{
	// 画像を設定
	const auto& pTexture = MyResources::Get().GetTextureManager()->GetTexture("Button");
	m_pButton->SetTexture(pTexture);
	// 頂点シェーダーのパスを渡す
	m_pButton->SetVertexShaderFilePath("Resources/Shaders/Counter/VS_Counter.cso");
	// ピクセルシェーダーのパスを渡す
	m_pButton->SetPixelShaderFilePath("Resources/Shaders/Counter/PS_Counter.cso");
	// シェーダーバッファサイズを設定
	m_pButton->SetShaderBufferSize(sizeof(SpriteSheetBuffer));
	// ボタンの初期化
	m_pButton->Initialize(width, height);
		// シェーダーリソースビューから画像のサイズを取得
	auto texSize = KumachiLib::GetTextureSize(pTexture);
	// 画像のサイズを基に0~1の範囲に正規化する(width基準でアス比を計算）
		// 矩形を設定
	// 位置を設定
	m_buttonRect.position = POSITION;
	DirectX::SimpleMath::Vector2 textureSize = {
		static_cast<float>(texSize.value().first),
		static_cast<float>(texSize.value().second) };
	DirectX::SimpleMath::Vector2 normalizedSize = {
		textureSize.x / textureSize.y,
		1.0f };
	// サイズを設定
	m_buttonRect.size = normalizedSize * 0.1f;
	// 当たり判定フラグを初期化
	m_isHit = false;
	// 前フレームの当たり判定フラグを初期化
	m_prevIsHit = false;
	// ホバー時の拡大率を初期化
	m_hoverScale = 1.0f;
	// アニメーションシーケンスを作成
	CreateAnimationSequence();
}

void ButtonBase::Update(float elapsedTime)
{
		// 名前空間の使用
	using namespace DirectX::SimpleMath;
	// 有効フラグが立っていない場合は何もしない
	if (!m_enable)return;
	// マウスの状態を取得
	auto& mouseState = MyResources::Get().GetInputManager()->GetMouseState();
	// マウスの座標を取得
	Vector2 mousePos = Vector2(static_cast<float>(mouseState.x), static_cast<float>(mouseState.y));
// 当たり判定を行う
	m_isHit = m_pButton->Hit(mousePos, m_buttonRect);
	// ホバーした瞬間だけ音を鳴らす
	if (!m_prevIsHit && m_isHit)
	{
		MyResources::Get().GetAudioManager()->PlaySound("UISelect", MyResources::Get().GetSettingManager()->GetSEVolume());
	}

	// スケールのターゲット値
	float target = m_isHit ? SCALE_ON : SCALE_OFF;
	// スムーズに補間
	m_hoverScale += (target - m_hoverScale) * (1.0f - expf(-SCALE_SPEED * elapsedTime));
	// ループの後で前フレーム記録を更新）
	m_prevIsHit = m_isHit;
	// マウスが当たったボタンの番号を設定
	m_isHit = true;
	// マウスが当たって左クリックされたら
	if (MouseClick::IsLeftMouseButtonPressed(mouseState) && m_pAnimation->IsPaused())
	{
		// クリックで再開
		m_pAnimation->Resume();
		// アニメーションシーケンスを進める
		m_pAnimation->AdvanceSequence();
		// ボタンが押されたフラグを立てる
		m_isPressed = true;
	}
	// アニメーションを更新
	m_pAnimation->Update(elapsedTime);
	// ボタンを更新
	m_pButton->Update(elapsedTime);
	// 定数バッファを更新
	UpdateConstantBuffer();
}

void ButtonBase::Render()
{
	Rect rect = m_buttonRect;
	rect.size = m_buttonRect.size * m_hoverScale;
	m_pButton->DrawQuadWithBuffer(rect, m_spriteSheetBuffer);
}

void ButtonBase::CreateAnimationSequence()
{

}

void ButtonBase::UpdateConstantBuffer()
{
		// 名前空間を使用
	using namespace DirectX::SimpleMath;
	// 定数バッファを更新
	// ワールド行列を単位行列に設定
	m_spriteSheetBuffer.matWorld = Matrix::Identity;
	// ビュー行列を単位行列に設定
	m_spriteSheetBuffer.matView = Matrix::Identity;
	// プロジェクション行列を単位行列に設定
	m_spriteSheetBuffer.matProj = Matrix::Identity;
	// アニメーションのコマを設定
	m_spriteSheetBuffer.count = Vector4(0.0f);
	// 高さを設定
	m_spriteSheetBuffer.height = Vector4((float)(m_frameRow));
	// 幅を設定
	m_spriteSheetBuffer.width = Vector4((float)(m_frameCol));
}
void ButtonBase::AdvanceAnimation()
{
	m_pAnimation->AdvanceSequence();
}