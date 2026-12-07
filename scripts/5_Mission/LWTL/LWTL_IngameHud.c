modded class IngameHud
{
	protected ImageWidget m_LWTL_BulletBadge;
	protected TextWidget m_LWTL_BulletCount;
	protected bool m_LWTL_BulletVisible;
	protected int m_LWTL_BulletShownCount = -1;
	protected float m_LWTL_AnchorX;
	protected float m_LWTL_AnchorY;
	protected bool m_LWTL_HasAnchor;

	override void Update(float timeslice)
	{
		super.Update(timeslice);

		LWTL_UpdateBulletBadge();
	}

	protected void LWTL_UpdateBulletBadge()
	{
		if (!m_Badges)
			return;

		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());

		int count = 0;
		if (player && player.IsAlive() && !player.LWTL_IsNearDeath())
			count = player.LWTL_GetGSWCount();

		LWTL_UpdateBulletAnchor();

		if (count <= 0)
		{
			LWTL_SetBulletBadgeVisible(false);
			return;
		}

		if (!m_LWTL_BulletBadge)
			LWTL_CreateBulletBadge();

		if (count != m_LWTL_BulletShownCount)
		{
			m_LWTL_BulletCount.SetText(count.ToString());
			m_LWTL_BulletShownCount = count;
		}

		if (!m_LWTL_HasAnchor)
			return;

		LWTL_PositionBulletBadge();
		LWTL_SetBulletBadgeVisible(true);
	}

	protected void LWTL_CreateBulletBadge()
	{
		WorkspaceWidget workspace = GetGame().GetWorkspace();

		// SOURCEALPHA | BLEND are what vanilla layouts set as 'src alpha' / 'mode blend'; without them the texture alpha is ignored
		m_LWTL_BulletBadge = ImageWidget.Cast(workspace.CreateWidget(ImageWidgetTypeID, 0, 0, 32, 32, WidgetFlags.EXACTPOS | WidgetFlags.EXACTSIZE | WidgetFlags.IGNOREPOINTER | WidgetFlags.SOURCEALPHA | WidgetFlags.BLEND, ARGB(255, 255, 255, 255), 0, null));
		m_LWTL_BulletBadge.LoadImageFile(0, "set:lwtl_hud image:bullet");
		m_LWTL_BulletBadge.SetImage(0);
		m_LWTL_BulletBadge.Show(false);

		m_LWTL_BulletCount = TextWidget.Cast(workspace.CreateWidget(TextWidgetTypeID, 0, 0, 22, 35, WidgetFlags.EXACTPOS | WidgetFlags.EXACTSIZE | WidgetFlags.CENTER | WidgetFlags.VCENTER | WidgetFlags.IGNOREPOINTER, ARGB(255, 255, 255, 255), 0, null));
		m_LWTL_BulletCount.SetOutline(2, ARGB(255, 0, 0, 0));
		m_LWTL_BulletCount.Show(false);
	}

	// Refreshed only while the vanilla badge row is visible, so the badge keeps its place during unconscious
	protected void LWTL_UpdateBulletAnchor()
	{
		if (!m_Badges.IsVisibleHierarchy())
			return;

		bool found = false;
		float leftX = 0;
		float leftY = 0;
		foreach (ImageWidget badge : m_BadgesWidgets)
		{
			if (!badge || !badge.IsVisibleHierarchy())
				continue;

			float bx;
			float by;
			badge.GetScreenPos(bx, by);
			if (!found || bx < leftX)
			{
				leftX = bx;
				leftY = by;
				found = true;
			}
		}

		if (found)
		{
			m_LWTL_AnchorX = leftX - 57 - 4;
			m_LWTL_AnchorY = leftY;
		}
		else
		{
			float panelX;
			float panelY;
			float panelW;
			float panelH;
			m_Badges.GetScreenPos(panelX, panelY);
			m_Badges.GetScreenSize(panelW, panelH);
			m_LWTL_AnchorX = panelX + panelW - 57;
			m_LWTL_AnchorY = panelY + (panelH - 35) / 2;
		}

		m_LWTL_HasAnchor = true;
	}

	protected void LWTL_PositionBulletBadge()
	{
		m_LWTL_BulletCount.SetScreenPos(m_LWTL_AnchorX, m_LWTL_AnchorY);
		m_LWTL_BulletBadge.SetScreenPos(m_LWTL_AnchorX + 22 + 1.5, m_LWTL_AnchorY + 1.5);
	}

	protected void LWTL_SetBulletBadgeVisible(bool visible)
	{
		if (!m_LWTL_BulletBadge || m_LWTL_BulletVisible == visible)
			return;

		m_LWTL_BulletVisible = visible;
		m_LWTL_BulletBadge.Show(visible);
		m_LWTL_BulletCount.Show(visible);

		if (visible)
		{
			float x;
			float y;
			float w;
			float h;
			m_LWTL_BulletBadge.GetScreenPos(x, y);
			m_LWTL_BulletBadge.GetScreenSize(w, h);
			string hierarchy = "hidden";
			if (m_LWTL_BulletBadge.IsVisibleHierarchy())
				hierarchy = "visible";
			Print("[LWTL] Bullet badge shown at " + x.ToString() + "," + y.ToString() + " size " + w.ToString() + "x" + h.ToString() + ", hierarchy " + hierarchy);
		}
	}
}
