//========= Copyright TBMG, All rights reserved. ==========================//
//
// Purpose: TBMG settings inside the game's Options dialog.
//          - Options -> Difficulty gets a "TBMG Settings" section (quick toggle
//            + button) injected below the difficulty choices.
//          - The button (or console "tbmg_settings") opens the full TBMG
//            Settings window: NPCs & Spawning, Father Brother, Gameplay,
//            Graphics & HUD, Tools. Every change applies instantly and is
//            saved to cfg/tbmg_settings.cfg (exec'd by autoexec.cfg).
//
//=============================================================================//

#include "cbase.h"
#include "tbmg_options_bridge.h"

#include "filesystem.h"
#include "ienginevgui.h"
#include <vgui/IPanel.h>
#include <vgui/IScheme.h>
#include <vgui/ISurface.h>
#include <vgui/IVGui.h>
#include <vgui_controls/Button.h>
#include <vgui_controls/CheckButton.h>
#include <vgui_controls/ComboBox.h>
#include <vgui_controls/Divider.h>
#include <vgui_controls/EditablePanel.h>
#include <vgui_controls/Frame.h>
#include <vgui_controls/Label.h>
#include <vgui_controls/PanelListPanel.h>
#include <vgui_controls/PropertySheet.h>
#include <vgui_controls/Slider.h>

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

namespace
{
	//-------------------------------------------------------------------------
	// Settings table
	//-------------------------------------------------------------------------
	enum TBMGRowType_t { ROW_HEADER, ROW_CHECK, ROW_SLIDER, ROW_COMBO, ROW_BUTTON };

	struct TBMGSetting_t
	{
		int			iPage;
		TBMGRowType_t type;
		const char *pszCvar;		// convar, or console command for ROW_BUTTON
		const char *pszLabel;
		const char *pszDefault;
		float		flMin;
		float		flMax;
		int			nDecimals;
		bool		bInvert;		// checkbox shows the opposite of the convar
		const char *pszOptions;		// ROW_COMBO: "value=Label|value=Label"
		bool		bSave;
	};

	enum { PAGE_NPCS, PAGE_BROTHER, PAGE_GAMEPLAY, PAGE_GRAPHICS, PAGE_TOOLS, NUM_PAGES };
	static const char *s_PageTitles[NUM_PAGES] = { "NPCs & Spawning", "Father Brother", "Gameplay", "Graphics & HUD", "Tools" };

	#define CHECK( page, cv, label, def )					{ page, ROW_CHECK, cv, label, def, 0, 1, 0, false, NULL, true }
	#define CHECKINV( page, cv, label, def )				{ page, ROW_CHECK, cv, label, def, 0, 1, 0, true, NULL, true }
	#define SLIDER( page, cv, label, def, mn, mx, dec )		{ page, ROW_SLIDER, cv, label, def, mn, mx, dec, false, NULL, true }
	#define COMBO( page, cv, label, def, opts )				{ page, ROW_COMBO, cv, label, def, 0, 0, 0, false, opts, true }
	#define BUTTON( page, cmd, label )						{ page, ROW_BUTTON, cmd, label, "", 0, 0, 0, false, NULL, false }
	#define HEADER( page, label )							{ page, ROW_HEADER, "", label, "", 0, 0, 0, false, NULL, false }

	static const TBMGSetting_t s_Settings[] =
	{
		HEADER( PAGE_NPCS, "Spawning" ),
		CHECK( PAGE_NPCS, "tbmg_natural_spawn", "Natural spawning (NPCs appear around the city)", "0" ),
		CHECK( PAGE_NPCS, "tbmg_stream_spawning", "Spawn around corners, disappear when out of sight", "1" ),
		SLIDER( PAGE_NPCS, "tbmg_natural_spawn_max", "Max spawned NPCs", "14", 1, 32, 0 ),
		SLIDER( PAGE_NPCS, "tbmg_npc_limit", "Total NPC limit (map + spawned)", "48", 8, 200, 0 ),
		SLIDER( PAGE_NPCS, "tbmg_natural_spawn_interval", "Seconds between spawns", "6", 1, 60, 0 ),
		CHECK( PAGE_NPCS, "tbmg_spawn_citizens", "Spawn Rebels / Citizens", "1" ),
		CHECK( PAGE_NPCS, "tbmg_spawn_combine", "Spawn Combine / Metrocops", "1" ),
		CHECK( PAGE_NPCS, "tbmg_spawn_monsters", "Spawn Zombies / Headcrabs / Antlions", "1" ),
		SLIDER( PAGE_NPCS, "tbmg_spawn_min_dist", "Closest spawn distance", "600", 300, 4000, 0 ),
		SLIDER( PAGE_NPCS, "tbmg_spawn_max_dist", "Farthest spawn distance", "4200", 800, 12000, 0 ),
		SLIDER( PAGE_NPCS, "tbmg_despawn_unseen_time", "Seconds out of sight before disappearing", "12", 3, 120, 0 ),
		SLIDER( PAGE_NPCS, "tbmg_despawn_unseen_min_dist", "Never disappear closer than", "1400", 300, 8000, 0 ),
		SLIDER( PAGE_NPCS, "tbmg_despawn_dist", "Always remove farther than", "5500", 1500, 16000, 0 ),
		HEADER( PAGE_NPCS, "NPC behaviour" ),
		CHECK( PAGE_NPCS, "tbmg_npc_watchdog", "Auto-unfreeze NPCs that stop moving", "1" ),
		SLIDER( PAGE_NPCS, "tbmg_npc_watchdog_time", "Seconds standing still before a nudge", "8", 3, 60, 0 ),
		COMBO( PAGE_NPCS, "ai_use_frame_think_limits", "NPC AI quality", "0", "0=Full (smoothest NPCs)|1=Limited (better FPS)" ),
		CHECK( PAGE_NPCS, "ai_ignoreplayers", "NPCs ignore you", "0" ),

		HEADER( PAGE_BROTHER, "Father Brother" ),
		CHECK( PAGE_BROTHER, "tbmg_brother_autospawn", "Spawn Father Brother with me on every map", "1" ),
		CHECK( PAGE_BROTHER, "tbmg_brother_follow", "He follows me automatically", "1" ),
		CHECK( PAGE_BROTHER, "tbmg_brother_directions", "He tells me where to go when I stand around", "1" ),
		CHECK( PAGE_BROTHER, "tbmg_brother_captions", "Show his subtitles", "1" ),
		SLIDER( PAGE_BROTHER, "tbmg_brother_chatty", "How much he talks (0 = only important lines)", "1.0", 0, 3, 1 ),
		BUTTON( PAGE_BROTHER, "tbmg_brother_spawn", "Spawn Father Brother now" ),
		BUTTON( PAGE_BROTHER, "tbmg_brother_spawn_hostile", "Spawn hostile Father Brother" ),
		BUTTON( PAGE_BROTHER, "tbmg_brother_where", "Ask him where to go" ),
		BUTTON( PAGE_BROTHER, "tbmg_brother_follow_toggle", "Follow me / Wait here" ),

		HEADER( PAGE_GAMEPLAY, "Gameplay" ),
		COMBO( PAGE_GAMEPLAY, "skill", "Difficulty", "2", "1=Easy|2=Normal|3=Hard" ),
		SLIDER( PAGE_GAMEPLAY, "host_timescale", "Game speed (slow motion < 1)", "1.0", 0.2f, 2.0f, 1 ),
		SLIDER( PAGE_GAMEPLAY, "sv_gravity", "Gravity", "600", 100, 1200, 0 ),
		CHECK( PAGE_GAMEPLAY, "sv_infinite_aux_power", "Infinite sprint & flashlight", "0" ),
		CHECK( PAGE_GAMEPLAY, "hud_fastswitch", "Fast weapon switch", "1" ),
		CHECK( PAGE_GAMEPLAY, "cl_autowepswitch", "Switch to weapons I pick up", "1" ),
		SLIDER( PAGE_GAMEPLAY, "g_ragdoll_maxcount", "Max dead bodies", "8", 0, 32, 0 ),
		SLIDER( PAGE_GAMEPLAY, "phys_timescale", "Physics speed", "1.0", 0.1f, 2.0f, 1 ),

		HEADER( PAGE_GRAPHICS, "View" ),
		SLIDER( PAGE_GRAPHICS, "fov_desired", "Field of view", "75", 75, 90, 0 ),
		SLIDER( PAGE_GRAPHICS, "viewmodel_fov", "Weapon field of view", "54", 40, 90, 0 ),
		CHECK( PAGE_GRAPHICS, "r_drawviewmodel", "Show my weapon", "1" ),
		CHECK( PAGE_GRAPHICS, "cl_drawhud", "Show HUD", "1" ),
		CHECK( PAGE_GRAPHICS, "crosshair", "Crosshair", "1" ),
		CHECK( PAGE_GRAPHICS, "cl_showfps", "Show FPS", "0" ),
		HEADER( PAGE_GRAPHICS, "Look" ),
		COMBO( PAGE_GRAPHICS, "mat_hdr_level", "Lighting (HDR)", "2", "0=Off|1=Bloom only|2=Full HDR" ),
		SLIDER( PAGE_GRAPHICS, "mat_bloomscale", "Bloom strength", "0.12", 0, 2, 2 ),
		CHECK( PAGE_GRAPHICS, "mat_motion_blur_enabled", "Motion blur", "0" ),
		COMBO( PAGE_GRAPHICS, "mat_picmip", "Texture quality", "1", "-1=Very high|0=High|1=Medium|2=Low" ),
		SLIDER( PAGE_GRAPHICS, "snd_musicvolume", "Music volume", "0", 0, 1, 2 ),

		HEADER( PAGE_TOOLS, "Quick actions (while playing)" ),
		BUTTON( PAGE_TOOLS, "tbmg_npc_unfreeze", "Unfreeze all NPCs" ),
		BUTTON( PAGE_TOOLS, "tbmg_natural_spawn_clear", "Remove spawned NPCs" ),
		BUTTON( PAGE_TOOLS, "tbmg_natural_spawn_status", "Print spawn status to console" ),
		BUTTON( PAGE_TOOLS, "tbmg_npc_count", "Print NPC count to console" ),
		BUTTON( PAGE_TOOLS, "tbmg_settings_reset", "Reset ALL TBMG settings to default" ),
	};

	static void TBMG_SaveSettings( void )
	{
		if ( !g_pFullFileSystem )
			return;

		FileHandle_t f = g_pFullFileSystem->Open( "cfg/tbmg_settings.cfg", "wt", "MOD" );
		if ( !f )
			return;

		g_pFullFileSystem->FPrintf( f, "// TBMG saved settings - written by Options -> TBMG Settings. Edit there.\n" );
		for ( int i = 0; i < ARRAYSIZE( s_Settings ); ++i )
		{
			const TBMGSetting_t &s = s_Settings[i];
			if ( !s.bSave || s.type == ROW_BUTTON || s.type == ROW_HEADER )
				continue;
			ConVarRef cv( s.pszCvar );
			if ( cv.IsValid() )
				g_pFullFileSystem->FPrintf( f, "%s \"%s\"\n", s.pszCvar, cv.GetString() );
		}
		g_pFullFileSystem->Close( f );
	}

	static void TBMG_SetCvar( const char *pszName, const char *pszValue )
	{
		char szCmd[256];
		Q_snprintf( szCmd, sizeof( szCmd ), "%s \"%s\"\n", pszName, pszValue );
		engine->ClientCmd_Unrestricted( szCmd );
	}

	static void TBMG_FormatValue( float flValue, int nDecimals, char *pszOut, int nOut )
	{
		Q_snprintf( pszOut, nOut, "%.*f", nDecimals, flValue );
	}

	//-------------------------------------------------------------------------
	// One page of rows
	//-------------------------------------------------------------------------
	class CTBMGSettingsPage : public vgui::PanelListPanel
	{
		DECLARE_CLASS_SIMPLE( CTBMGSettingsPage, vgui::PanelListPanel );

	public:
		CTBMGSettingsPage( vgui::Panel *parent, int iPage )
			: BaseClass( parent, "TBMGSettingsPage" ), m_iPage( iPage )
		{
			SetProportional( false );
			SetFirstColumnWidth( 260 );
			SetVerticalBufferPixels( 4 );

			for ( int i = 0; i < ARRAYSIZE( s_Settings ); ++i )
			{
				const TBMGSetting_t &s = s_Settings[i];
				if ( s.iPage != iPage )
					continue;

				Row_t row;
				row.iSetting = i;
				row.pControl = NULL;
				row.pLabel = NULL;

				switch ( s.type )
				{
				case ROW_HEADER:
				{
					vgui::Label *pLabel = new vgui::Label( this, "Header", s.pszLabel );
					pLabel->SetTall( 24 );
					AddItem( NULL, pLabel );
					row.pLabel = pLabel;
					break;
				}
				case ROW_CHECK:
				{
					vgui::CheckButton *pCheck = new vgui::CheckButton( this, s.pszCvar, s.pszLabel );
					pCheck->AddActionSignalTarget( this );
					AddItem( NULL, pCheck );
					row.pControl = pCheck;
					break;
				}
				case ROW_SLIDER:
				{
					vgui::Label *pLabel = new vgui::Label( this, "SliderLabel", s.pszLabel );
					vgui::Slider *pSlider = new vgui::Slider( this, s.pszCvar );
					pSlider->SetRange( 0, SliderSteps( s ) );
					pSlider->SetTall( 24 );
					pSlider->AddActionSignalTarget( this );
					AddItem( pLabel, pSlider );
					row.pControl = pSlider;
					row.pLabel = pLabel;
					break;
				}
				case ROW_COMBO:
				{
					vgui::Label *pLabel = new vgui::Label( this, "ComboLabel", s.pszLabel );
					vgui::ComboBox *pCombo = new vgui::ComboBox( this, s.pszCvar, 6, false );
					char szOpts[512];
					Q_strncpy( szOpts, s.pszOptions, sizeof( szOpts ) );
					for ( char *pTok = strtok( szOpts, "|" ); pTok; pTok = strtok( NULL, "|" ) )
					{
						char *pEq = strchr( pTok, '=' );
						if ( !pEq )
							continue;
						*pEq = 0;
						KeyValues *kv = new KeyValues( "data", "value", pTok );
						pCombo->AddItem( pEq + 1, kv );
						kv->deleteThis();
					}
					pCombo->AddActionSignalTarget( this );
					AddItem( pLabel, pCombo );
					row.pControl = pCombo;
					row.pLabel = pLabel;
					break;
				}
				case ROW_BUTTON:
				{
					char szCmd[128];
					Q_snprintf( szCmd, sizeof( szCmd ), "run:%s", s.pszCvar );
					vgui::Button *pButton = new vgui::Button( this, s.pszCvar, s.pszLabel, this, szCmd );
					pButton->SetTall( 24 );
					AddItem( NULL, pButton );
					row.pControl = pButton;
					break;
				}
				}

				m_Rows.AddToTail( row );
			}

			SyncFromConVars();
		}

		static int SliderSteps( const TBMGSetting_t &s )
		{
			float flScale = powf( 10.0f, (float)s.nDecimals );
			return MAX( 1, (int)( ( s.flMax - s.flMin ) * flScale + 0.5f ) );
		}

		static float SliderToValue( const TBMGSetting_t &s, int iPos )
		{
			return s.flMin + iPos / powf( 10.0f, (float)s.nDecimals );
		}

		static int ValueToSlider( const TBMGSetting_t &s, float flValue )
		{
			flValue = clamp( flValue, s.flMin, s.flMax );
			return (int)( ( flValue - s.flMin ) * powf( 10.0f, (float)s.nDecimals ) + 0.5f );
		}

		void SyncFromConVars( void )
		{
			m_bSyncing = true;
			for ( int r = 0; r < m_Rows.Count(); ++r )
			{
				const TBMGSetting_t &s = s_Settings[ m_Rows[r].iSetting ];
				ConVarRef cv( s.pszCvar );
				const bool bValid = cv.IsValid();

				if ( s.type == ROW_CHECK )
				{
					vgui::CheckButton *pCheck = static_cast< vgui::CheckButton * >( m_Rows[r].pControl );
					bool bOn = bValid ? cv.GetBool() : ( atoi( s.pszDefault ) != 0 );
					pCheck->SetSelected( s.bInvert ? !bOn : bOn );
					pCheck->SetEnabled( bValid );
				}
				else if ( s.type == ROW_SLIDER )
				{
					vgui::Slider *pSlider = static_cast< vgui::Slider * >( m_Rows[r].pControl );
					float v = bValid ? cv.GetFloat() : atof( s.pszDefault );
					pSlider->SetValue( ValueToSlider( s, v ), false );
					pSlider->SetEnabled( bValid );
					UpdateSliderLabel( r, v );
				}
				else if ( s.type == ROW_COMBO )
				{
					vgui::ComboBox *pCombo = static_cast< vgui::ComboBox * >( m_Rows[r].pControl );
					const char *pszCur = bValid ? cv.GetString() : s.pszDefault;
					for ( int item = 0; item < pCombo->GetItemCount(); ++item )
					{
						KeyValues *kv = pCombo->GetItemUserData( pCombo->GetItemIDFromRow( item ) );
						if ( kv && atof( kv->GetString( "value" ) ) == atof( pszCur ) )
						{
							pCombo->ActivateItemByRow( item );
							break;
						}
					}
					pCombo->SetEnabled( bValid );
				}
			}
			m_bSyncing = false;
		}

		void UpdateSliderLabel( int r, float flValue )
		{
			const TBMGSetting_t &s = s_Settings[ m_Rows[r].iSetting ];
			if ( !m_Rows[r].pLabel )
				return;
			char szVal[32], szText[160];
			TBMG_FormatValue( flValue, s.nDecimals, szVal, sizeof( szVal ) );
			Q_snprintf( szText, sizeof( szText ), "%s:  %s", s.pszLabel, szVal );
			m_Rows[r].pLabel->SetText( szText );
		}

		int FindRow( vgui::Panel *pPanel )
		{
			for ( int r = 0; r < m_Rows.Count(); ++r )
			{
				if ( m_Rows[r].pControl == pPanel )
					return r;
			}
			return -1;
		}

		MESSAGE_FUNC_PTR( OnCheckButtonChecked, "CheckButtonChecked", panel )
		{
			int r = FindRow( panel );
			if ( r < 0 || m_bSyncing )
				return;
			const TBMGSetting_t &s = s_Settings[ m_Rows[r].iSetting ];
			bool bOn = static_cast< vgui::CheckButton * >( panel )->IsSelected();
			if ( s.bInvert )
				bOn = !bOn;
			TBMG_SetCvar( s.pszCvar, bOn ? "1" : "0" );
			Changed();
		}

		MESSAGE_FUNC_PARAMS( OnSliderMoved, "SliderMoved", data )
		{
			vgui::Panel *pPanel = static_cast< vgui::Panel * >( data->GetPtr( "panel" ) );
			int r = FindRow( pPanel );
			if ( r < 0 || m_bSyncing )
				return;
			const TBMGSetting_t &s = s_Settings[ m_Rows[r].iSetting ];
			float v = SliderToValue( s, static_cast< vgui::Slider * >( pPanel )->GetValue() );
			char szVal[32];
			TBMG_FormatValue( v, s.nDecimals, szVal, sizeof( szVal ) );
			TBMG_SetCvar( s.pszCvar, szVal );
			UpdateSliderLabel( r, v );
			Changed();
		}

		MESSAGE_FUNC_PTR( OnTextChanged, "TextChanged", panel )
		{
			int r = FindRow( panel );
			if ( r < 0 || m_bSyncing )
				return;
			const TBMGSetting_t &s = s_Settings[ m_Rows[r].iSetting ];
			KeyValues *kv = static_cast< vgui::ComboBox * >( panel )->GetActiveItemUserData();
			if ( kv )
			{
				TBMG_SetCvar( s.pszCvar, kv->GetString( "value" ) );
				Changed();
			}
		}

		virtual void OnCommand( const char *command )
		{
			if ( !Q_strnicmp( command, "run:", 4 ) )
			{
				char szCmd[160];
				Q_snprintf( szCmd, sizeof( szCmd ), "%s\n", command + 4 );
				engine->ClientCmd_Unrestricted( szCmd );
				return;
			}
			BaseClass::OnCommand( command );
		}

		void Changed( void )
		{
			m_flSaveTime = gpGlobals ? gpGlobals->realtime + 0.5f : 0.0f;
			TBMG_SaveSettings();
		}

	private:
		struct Row_t
		{
			int iSetting;
			vgui::Panel *pControl;
			vgui::Label *pLabel;
		};
		CUtlVector< Row_t > m_Rows;
		int m_iPage;
		bool m_bSyncing = false;
		float m_flSaveTime = 0.0f;
	};

	//-------------------------------------------------------------------------
	// The full settings window
	//-------------------------------------------------------------------------
	class CTBMGSettingsFrame : public vgui::Frame
	{
		DECLARE_CLASS_SIMPLE( CTBMGSettingsFrame, vgui::Frame );

	public:
		CTBMGSettingsFrame( vgui::VPANEL parent )
			: BaseClass( NULL, "TBMGSettingsFrame" )
		{
			SetParent( parent );
			SetProportional( false );
			SetScheme( "SourceScheme" );
			SetTitle( "TBMG Settings", true );
			SetSizeable( false );
			SetDeleteSelfOnClose( false );
			SetMoveable( true );
			SetSize( 620, 520 );

			m_pSheet = new vgui::PropertySheet( this, "TBMGSettingsSheet" );
			for ( int i = 0; i < NUM_PAGES; ++i )
			{
				m_pPages[i] = new CTBMGSettingsPage( m_pSheet, i );
				m_pSheet->AddPage( m_pPages[i], s_PageTitles[i] );
			}

			m_pNote = new vgui::Label( this, "TBMGNote", "Changes apply instantly and are saved. Some need a map restart." );
			m_pClose = new vgui::Button( this, "TBMGClose", "Close", this, "Close" );
		}

		virtual void PerformLayout( void )
		{
			BaseClass::PerformLayout();
			int w, h;
			GetSize( w, h );
			m_pSheet->SetBounds( 12, 32, w - 24, h - 80 );
			m_pNote->SetBounds( 14, h - 40, w - 120, 24 );
			m_pClose->SetBounds( w - 96, h - 40, 80, 26 );
		}

		void Open( void )
		{
			for ( int i = 0; i < NUM_PAGES; ++i )
				m_pPages[i]->SyncFromConVars();

			int sw, sh;
			vgui::surface()->GetScreenSize( sw, sh );
			int w, h;
			GetSize( w, h );
			SetPos( ( sw - w ) / 2, ( sh - h ) / 2 );
			SetVisible( true );
			Activate();
			MoveToFront();
			RequestFocus();
		}

		virtual void OnCommand( const char *command )
		{
			if ( !Q_stricmp( command, "Close" ) )
			{
				TBMG_SaveSettings();
				Close();
				return;
			}
			BaseClass::OnCommand( command );
		}

	private:
		vgui::PropertySheet *m_pSheet;
		CTBMGSettingsPage *m_pPages[NUM_PAGES];
		vgui::Label *m_pNote;
		vgui::Button *m_pClose;
	};

	static CTBMGSettingsFrame *s_pSettingsFrame = NULL;

	static void TBMG_OpenSettingsFrame( void )
	{
		if ( !enginevgui )
			return;
		if ( !s_pSettingsFrame )
		{
			s_pSettingsFrame = new CTBMGSettingsFrame( enginevgui->GetPanel( PANEL_GAMEUIDLL ) );
		}
		s_pSettingsFrame->Open();
	}

	//-------------------------------------------------------------------------
	// Small section injected into Options -> Difficulty
	//-------------------------------------------------------------------------
	class CTBMGOptionsEmbedPanel : public vgui::EditablePanel
	{
		DECLARE_CLASS_SIMPLE( CTBMGOptionsEmbedPanel, vgui::EditablePanel );

	public:
		CTBMGOptionsEmbedPanel( vgui::Panel *parent )
			: BaseClass( parent, "TBMGOptionsEmbedPanel" )
		{
			SetAutoDelete( false );
			SetProportional( false );
			SetScheme( "SourceScheme" );
			SetPaintBackgroundEnabled( false );
			SetPaintBorderEnabled( false );

			m_pDivider = new vgui::Divider( this, "TBMGDivider" );
			m_pTitleLabel = new vgui::Label( this, "TBMGTitleLabel", "TBMG settings:" );
			m_pEnableCheck = new vgui::CheckButton( this, "TBMGNaturalSpawnCheck", "Natural spawning" );
			m_pOpenButton = new vgui::Button( this, "TBMGOpenSettings", "TBMG Settings...", this, "OpenTBMGSettings" );
			m_pDescLabel = new vgui::Label( this, "TBMGDescLabel", "NPCs, spawning, Father Brother, gameplay, graphics and more." );
			m_pDescLabel->SetContentAlignment( vgui::Label::a_northwest );
			m_pDescLabel->SetWrap( true );
			m_pEnableCheck->AddActionSignalTarget( this );
			SyncFromConVar();
		}

		virtual void ApplySchemeSettings( vgui::IScheme *pScheme )
		{
			BaseClass::ApplySchemeSettings( pScheme );
			if ( !pScheme )
				return;
			vgui::HFont hSmall = pScheme->GetFont( "DefaultSmall", false );
			if ( hSmall != vgui::INVALID_FONT )
				m_pDescLabel->SetFont( hSmall );
		}

		virtual void PerformLayout( void )
		{
			BaseClass::PerformLayout();
			int wide = MAX( GetWide(), 360 );
			m_pDivider->SetBounds( 0, 0, wide, 2 );
			m_pTitleLabel->SetBounds( 0, 6, 140, 18 );
			m_pEnableCheck->SetBounds( -4, 26, 200, 22 );
			m_pOpenButton->SetBounds( wide - 160, 24, 156, 26 );
			m_pDescLabel->SetBounds( 0, 54, wide, 30 );
		}

		void SyncFromConVar( void )
		{
			ConVarRef naturalSpawn( "tbmg_natural_spawn" );
			if ( naturalSpawn.IsValid() && m_pEnableCheck->IsSelected() != naturalSpawn.GetBool() )
				m_pEnableCheck->SetSelected( naturalSpawn.GetBool() );
		}

		MESSAGE_FUNC_PTR( OnCheckButtonChecked, "CheckButtonChecked", panel )
		{
			if ( panel != m_pEnableCheck )
				return;
			ConVarRef naturalSpawn( "tbmg_natural_spawn" );
			if ( naturalSpawn.IsValid() && naturalSpawn.GetBool() != m_pEnableCheck->IsSelected() )
			{
				TBMG_SetCvar( "tbmg_natural_spawn", m_pEnableCheck->IsSelected() ? "1" : "0" );
				TBMG_SaveSettings();
			}
		}

		virtual void OnCommand( const char *command )
		{
			if ( !Q_stricmp( command, "OpenTBMGSettings" ) )
			{
				TBMG_OpenSettingsFrame();
				return;
			}
			BaseClass::OnCommand( command );
		}

	private:
		vgui::Divider *m_pDivider;
		vgui::Label *m_pTitleLabel;
		vgui::CheckButton *m_pEnableCheck;
		vgui::Button *m_pOpenButton;
		vgui::Label *m_pDescLabel;
	};

	static vgui::VPANEL FindPanelRecursive( vgui::VPANEL root, const char *pszName, bool bRequireVisible, int nDepth )
	{
		if ( !root || nDepth > 8 )
			return NULL;

		const char *pszCurName = vgui::ipanel()->GetName( root );
		if ( pszCurName && !Q_stricmp( pszCurName, pszName ) )
		{
			if ( !bRequireVisible || vgui::ipanel()->IsVisible( root ) )
				return root;
		}

		const int nChildren = vgui::ipanel()->GetChildCount( root );
		for ( int i = 0; i < nChildren; ++i )
		{
			vgui::VPANEL child = vgui::ipanel()->GetChild( root, i );
			if ( bRequireVisible && child && !vgui::ipanel()->IsVisible( child ) )
				continue;

			vgui::VPANEL found = FindPanelRecursive( child, pszName, bRequireVisible, nDepth + 1 );
			if ( found )
				return found;
		}

		return NULL;
	}

	class CTBMGOptionsWatcher : public vgui::Panel
	{
		DECLARE_CLASS_SIMPLE( CTBMGOptionsWatcher, vgui::Panel );

	public:
		CTBMGOptionsWatcher( vgui::VPANEL parent )
			: BaseClass( NULL, "TBMGOptionsWatcher" )
		{
			SetParent( parent );
			SetVisible( false );
			SetMouseInputEnabled( false );
			SetKeyBoardInputEnabled( false );

			m_pEmbedPanel = new CTBMGOptionsEmbedPanel( this );
			m_pEmbedPanel->SetVisible( false );

			vgui::ivgui()->AddTickSignal( GetVPanel(), 50 );
		}

		~CTBMGOptionsWatcher( void )
		{
			if ( m_pEmbedPanel )
			{
				m_pEmbedPanel->SetParent( (vgui::VPANEL)NULL );
				delete m_pEmbedPanel;
				m_pEmbedPanel = NULL;
			}
		}

		virtual void OnTick( void )
		{
			if ( !m_pEmbedPanel || !enginevgui )
				return;

			vgui::VPANEL targetPage = NULL;
			bool bIsMultiplayerFallback = false;

			if ( enginevgui->IsGameUIVisible() )
			{
				vgui::VPANEL gameUIRoot = enginevgui->GetPanel( PANEL_GAMEUIDLL );
				if ( gameUIRoot )
				{
					vgui::VPANEL optionsDlg = FindPanelRecursive( gameUIRoot, "OptionsDialog", true, 0 );
					if ( optionsDlg )
					{
						vgui::VPANEL skillRadio = FindPanelRecursive( optionsDlg, "Skill1Radio", true, 0 );
						if ( skillRadio )
						{
							targetPage = vgui::ipanel()->GetParent( skillRadio );
						}
						else if ( !FindPanelRecursive( optionsDlg, "Skill1Radio", false, 0 ) )
						{
							targetPage = FindPanelRecursive( optionsDlg, "OptionsSubMultiplayer", true, 0 );
							bIsMultiplayerFallback = ( targetPage != NULL );
						}
					}
				}
			}

			if ( targetPage )
			{
				int parentW = 496;
				int parentH = 312;
				vgui::ipanel()->GetSize( targetPage, parentW, parentH );

				const int x = 34;
				const int y = bIsMultiplayerFallback ? MAX( 220, parentH - 90 ) : 228;
				const int w = MAX( 360, parentW - 68 );
				const int h = MAX( 86, parentH - y - 4 );

				bool bNeedLayout = false;
				if ( m_pEmbedPanel->GetVParent() != targetPage )
				{
					m_pEmbedPanel->SetParent( targetPage );
					m_pEmbedPanel->SyncFromConVar();
					bNeedLayout = true;
				}

				int curX = 0, curY = 0, curW = 0, curH = 0;
				m_pEmbedPanel->GetBounds( curX, curY, curW, curH );
				if ( curX != x || curY != y || curW != w || curH != h )
				{
					m_pEmbedPanel->SetBounds( x, y, w, h );
					bNeedLayout = true;
				}

				if ( !m_pEmbedPanel->IsVisible() )
				{
					m_pEmbedPanel->SyncFromConVar();
					m_pEmbedPanel->SetVisible( true );
					bNeedLayout = true;
				}

				if ( bNeedLayout )
				{
					m_pEmbedPanel->MoveToFront();
					m_pEmbedPanel->InvalidateLayout( false, true );
				}
			}
			else
			{
				if ( m_pEmbedPanel->IsVisible() )
					m_pEmbedPanel->SetVisible( false );
				if ( m_pEmbedPanel->GetVParent() != GetVPanel() )
					m_pEmbedPanel->SetParent( GetVPanel() );
			}

			// The settings window lives on top of GameUI; hide it with the menu.
			if ( s_pSettingsFrame && s_pSettingsFrame->IsVisible() && !enginevgui->IsGameUIVisible() )
				s_pSettingsFrame->SetVisible( false );
		}

		vgui::VPANEL GetEmbedParent( void ) const
		{
			return m_pEmbedPanel ? m_pEmbedPanel->GetVParent() : NULL;
		}

		bool IsEmbedVisible( void ) const
		{
			return m_pEmbedPanel && m_pEmbedPanel->IsVisible();
		}

	private:
		CTBMGOptionsEmbedPanel *m_pEmbedPanel;
	};

	static CTBMGOptionsWatcher *s_pOptionsWatcher = NULL;

	static void DumpVisibleTree_r( vgui::VPANEL panel, int depth )
	{
		if ( !panel || depth > 5 )
			return;

		int x = 0, y = 0, w = 0, h = 0;
		vgui::ipanel()->GetPos( panel, x, y );
		vgui::ipanel()->GetSize( panel, w, h );
		Msg( "%*s- %s (vis=%d pos=%d,%d size=%dx%d)\n",
			depth * 2, "",
			vgui::ipanel()->GetName( panel ),
			vgui::ipanel()->IsVisible( panel ) ? 1 : 0,
			x, y, w, h );

		const int nChildren = vgui::ipanel()->GetChildCount( panel );
		for ( int i = 0; i < nChildren; ++i )
		{
			DumpVisibleTree_r( vgui::ipanel()->GetChild( panel, i ), depth + 1 );
		}
	}
}

void TBMG_OptionsBridge_Create( vgui::VPANEL parent )
{
	if ( !s_pOptionsWatcher )
	{
		s_pOptionsWatcher = new CTBMGOptionsWatcher( parent );
	}
}

void TBMG_OptionsBridge_Destroy( void )
{
	if ( s_pSettingsFrame )
	{
		s_pSettingsFrame->MarkForDeletion();
		s_pSettingsFrame = NULL;
	}
	if ( s_pOptionsWatcher )
	{
		s_pOptionsWatcher->MarkForDeletion();
		s_pOptionsWatcher = NULL;
	}
}

CON_COMMAND( tbmg_settings, "Open the TBMG Settings window." )
{
	TBMG_OpenSettingsFrame();
}

CON_COMMAND( tbmg_settings_reset, "Reset every TBMG setting to its default." )
{
	for ( int i = 0; i < ARRAYSIZE( s_Settings ); ++i )
	{
		const TBMGSetting_t &s = s_Settings[i];
		if ( s.type == ROW_CHECK || s.type == ROW_SLIDER || s.type == ROW_COMBO )
			TBMG_SetCvar( s.pszCvar, s.pszDefault );
	}
	engine->ClientCmd_Unrestricted( "wait 5; tbmg_settings_save\n" );
	if ( s_pSettingsFrame && s_pSettingsFrame->IsVisible() )
		s_pSettingsFrame->Open();
}

CON_COMMAND( tbmg_settings_save, "Save TBMG settings to cfg/tbmg_settings.cfg." )
{
	TBMG_SaveSettings();
}

CON_COMMAND( tbmg_options_debug, "Dump GameUI Options panel hierarchy and TBMG settings embed state." )
{
	if ( !enginevgui )
		return;

	vgui::VPANEL gameUIRoot = enginevgui->GetPanel( PANEL_GAMEUIDLL );
	vgui::VPANEL optionsDlg = gameUIRoot ? FindPanelRecursive( gameUIRoot, "OptionsDialog", false, 0 ) : NULL;

	Msg( "[TBMG Options Bridge] GameUIVisible=%d EmbedVisible=%d EmbedParent=%s\n",
		enginevgui->IsGameUIVisible() ? 1 : 0,
		( s_pOptionsWatcher && s_pOptionsWatcher->IsEmbedVisible() ) ? 1 : 0,
		( s_pOptionsWatcher && s_pOptionsWatcher->GetEmbedParent() ) ? vgui::ipanel()->GetName( s_pOptionsWatcher->GetEmbedParent() ) : "NULL" );

	if ( optionsDlg )
		DumpVisibleTree_r( optionsDlg, 0 );
	else
		Msg( "  OptionsDialog not currently constructed.\n" );
}
