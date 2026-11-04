#include "Button.h"
#include "../Manager/InputManager.h"
#include "Transform.h"
#include "../Object/Object.h"

#include "../Manager/AssetManager.h"
#include "../Asset/Font.h"

void Button::Begin(HWND WindowHandle)
{
}

void Button::Update()
{
	if (Interactive())
	{
		if (State == ButtonState::None || State == ButtonState::OnMouseExit)
		{
			State = ButtonState::OnMouseEnter;
#ifdef _DEBUG
			printf("ButtonComponent : Enter Event Occured\n");
#endif 
		}
		else if (State == ButtonState::OnMouseEnter)
		{
			State = ButtonState::OnMouseOver;
			if (InputManager::GetInstance().IsPressed(VK_LBUTTON))
			{
				State = ButtonState::OnMouseDown;
			}
		}
		else if (State == ButtonState::OnMouseOver)
		{
			// Click
			if (InputManager::GetInstance().IsPressed(VK_LBUTTON))
			{
				State = ButtonState::OnMouseDown;
			}
		}
		else if (State == ButtonState::OnMouseDown)
		{
			if (InputManager::GetInstance().IsReleased(VK_LBUTTON))
			{
#ifdef _DEBUG
				printf("ButtonComponent : Click Event Occured\n");
#endif
				State = ButtonState::OnMouseUp;
				OnClickEvent.BroadCast();
			}
		}
		else if (State == ButtonState::OnMouseUp)
		{
			State = ButtonState::OnMouseOver;
		}
	}
	else
	{
		if (State == ButtonState::None || State == ButtonState::OnMouseEnter || State == ButtonState::OnMouseOver || State == ButtonState::OnMouseUp)
		{
			State = ButtonState::OnMouseExit;
#ifdef _DEBUG
			printf("ButtonComponent : Exit Event Occured\n");
#endif 
		}
	}
}

void Button::Render(HDC dc)
{
	Component::Render(dc);

	Transform* TransformComp = GetOwner()->GetComponent<Transform>();
	UMath::Vector2 Position = TransformComp->GetPosition();
	UMath::Vector2 Scale = TransformComp->GetScale();

	if (State == ButtonState::None || State == ButtonState::OnMouseUp || State == ButtonState::OnMouseExit || State == ButtonState::OnMouseEnter)
	{
		if (ButtonTexture[0])
		{
			Gdiplus::Graphics Graphics(dc);

			Graphics.SetInterpolationMode(
				Gdiplus::InterpolationModeHighQualityBicubic
			);

			Graphics.DrawImage(
				ButtonTexture[0]->GetSource(),
				(INT)(Position.x - Scale.x / 2.f),
				(INT)(Position.y - Scale.y / 2.f),
				(INT)Scale.x,
				(INT)Scale.y
			);
		}
		else
		{
			Rectangle(dc,
				int(Position.x - Scale.x / 2.f),
				int(Position.y - Scale.y / 2.f),
				int(Position.x + Scale.x / 2.f),
				int(Position.y + Scale.y / 2.f));
		}
	}
	else if (State == ButtonState::OnMouseOver)
	{
		if (ButtonTexture[2])
		{
			Gdiplus::Graphics Graphics(dc);

			Graphics.SetInterpolationMode(
				Gdiplus::InterpolationModeHighQualityBicubic
			);

			Graphics.DrawImage(
				ButtonTexture[2]->GetSource(),
				(INT)(Position.x - Scale.x / 2.f),
				(INT)(Position.y - Scale.y / 2.f),
				(INT)Scale.x,
				(INT)Scale.y
			);
		}
		else
		{
			Rectangle(dc,
				int(Position.x - Scale.x / 2.f),
				int(Position.y - Scale.y / 2.f),
				int(Position.x + Scale.x / 2.f),
				int(Position.y + Scale.y / 2.f));
		}
	}
	else if (State == ButtonState::OnMouseDown)
	{
		if (ButtonTexture[1])
		{
			Gdiplus::Graphics Graphics(dc);

			Graphics.SetInterpolationMode(
				Gdiplus::InterpolationModeHighQualityBicubic
			);

			Graphics.DrawImage(
				ButtonTexture[1]->GetSource(),
				(INT)(Position.x - Scale.x / 2.f),
				(INT)(Position.y - Scale.y / 2.f),
				(INT)Scale.x,
				(INT)Scale.y
			);
		}
		else
		{
			Rectangle(dc,
				int(Position.x - Scale.x / 2.f),
				int(Position.y - Scale.y / 2.f),
				int(Position.x + Scale.x / 2.f),
				int(Position.y + Scale.y / 2.f));
		}
	}

	Font* font = AssetManager::GetInstance().GetAsset<Font>(L"Pretendard-Bold");
	SelectObject(dc, font->GetFont());

	SetBkMode(dc, TRANSPARENT);
	SetTextColor(dc, RGB(0, 0, 0));

	RECT rect = { (LONG)(Position.x - Scale.x / 2.f), (LONG)(Position.y - Scale.y / 2.f), (LONG)(Position.x + Scale.x / 2.f), (LONG)(Position.y + Scale.y / 2.f) };
	DrawTextW(dc, L"Test", -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void Button::End()
{

}

bool Button::Interactive()
{
	bool Result = true;

	POINT MousePosition = InputManager::GetInstance().GetMousePosition();
	Transform* TransformComp = GetOwner()->GetComponent<Transform>();
	UMath::Vector2 Position = TransformComp->GetPosition();
	UMath::Vector2 Scale = TransformComp->GetScale();

	assert(Scale.x > 0.0f && Scale.y > 0.0f);

	if (Position.x - Scale.x / 2.f >= MousePosition.x || Position.x + Scale.x / 2.f <= MousePosition.x) Result = false;
	if (Position.y - Scale.y / 2.f >= MousePosition.y || Position.y + Scale.y / 2.f <= MousePosition.y) Result = false;

	return Result;
}