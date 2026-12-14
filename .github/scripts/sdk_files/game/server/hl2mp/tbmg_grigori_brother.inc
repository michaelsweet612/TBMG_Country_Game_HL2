//========= Copyright TBMG, All rights reserved. ==========================//
//
// Purpose: "Father Brother" (npc_grigori_brother / npc_grigori_brother_hostile)
//          ported from TbMg's Country Collection (Garry's Mod Lua) to C++.
//          Compiled at the end of hl2/npc_monk.cpp so it can derive from CNPC_Monk.
//
//          - Auto-follows the player (friendly), catches up when left behind
//          - 130 voice clips with gold on-screen captions and jaw lip-sync
//          - Gives directions ("go left", "this way", "over there") toward
//            places you haven't been yet, and calls out enemies
//          - Turns on a player who keeps shooting him
//
//=============================================================================//

#include "hl2mp/tbmg_grigori_brother_voice.h"

ConVar tbmg_brother_autospawn( "tbmg_brother_autospawn", "1", FCVAR_ARCHIVE, "Spawn Father Brother next to the player on every map, already following." );
ConVar tbmg_brother_follow( "tbmg_brother_follow", "1", FCVAR_ARCHIVE, "Friendly Father Brother follows the player automatically." );
ConVar tbmg_brother_chatty( "tbmg_brother_chatty", "1.0", FCVAR_ARCHIVE, "How often Father Brother talks when idle (0 = only important lines, 2 = twice as often).", true, 0.0f, true, 3.0f );
ConVar tbmg_brother_captions( "tbmg_brother_captions", "1", FCVAR_ARCHIVE, "Show Father Brother's subtitles on screen." );
ConVar tbmg_brother_directions( "tbmg_brother_directions", "1", FCVAR_ARCHIVE, "Father Brother tells you where to go when you stand around." );

static const float BROTHER_CAPTION_RADIUS   = 1100.0f;
static const float BROTHER_GLOBAL_GAP       = 1.0f;
static const float BROTHER_CLIP_COOLDOWN    = 75.0f;
static const float BROTHER_CATCHUP_DIST     = 2200.0f;
static const float BROTHER_POI_VISITED_DIST = 350.0f;
static const int   BROTHER_BETRAYAL_HITS    = 10;
static const int   BROTHER_MAX_SEEN         = 64;

static const TBMGVoiceCategory_t *Brother_FindCategory( const char *pszName )
{
	for ( int i = 0; i < ARRAYSIZE( s_TBMGBrotherVoice ); ++i )
	{
		if ( !Q_stricmp( s_TBMGBrotherVoice[i].name, pszName ) )
			return &s_TBMGBrotherVoice[i];
	}
	return NULL;
}

class CNPC_GrigoriBrother : public CNPC_Monk
{
	DECLARE_CLASS( CNPC_GrigoriBrother, CNPC_Monk );
	DECLARE_DATADESC();

public:
	CNPC_GrigoriBrother();

	virtual void	Spawn( void );
	virtual void	Precache( void );
	virtual bool	CreateBehaviors( void );
	virtual Class_T	Classify( void );
	virtual int		ObjectCaps( void ) { return BaseClass::ObjectCaps() | FCAP_IMPULSE_USE; }
	virtual void	Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	virtual void	PrescheduleThink( void );
	virtual void	TraceAttack( const CTakeDamageInfo &info, const Vector &vecDir, trace_t *ptr, CDmgAccumulator *pAccumulator );
	virtual int		OnTakeDamage_Alive( const CTakeDamageInfo &info );
	virtual bool	SpeakIfAllowed( AIConcept_t concept, const char *modifiers = NULL, bool bRespondingToPlayer = false, char *pszOutResponseChosen = NULL, size_t bufsize = 0 ) { return false; }
	virtual void	Event_Killed( const CTakeDamageInfo &info );

	bool	IsHostileBrother( void ) const { return m_bHostile; }
	bool	IsFollowingPlayer( void ) { return !m_bHostile && m_bWantFollow && m_FollowBehavior.GetFollowTarget() != NULL; }
	bool	SayCategory( const char *pszCategory, bool bImportant = false );
	void	GiveDirections( CBasePlayer *pPlayer, bool bAsked );
	void	SetFollowing( CBasePlayer *pPlayer, bool bFollow, bool bSpeak );

private:
	CBasePlayer *GetNearestPlayer( float *pflDist = NULL );
	void	UpdateSpeech( void );
	void	ShowCaption( const char *pszText, float flHold );
	void	UpdateFollowing( CBasePlayer *pPlayer, float flDist );
	void	UpdateIdleTalk( CBasePlayer *pPlayer, float flDist );
	void	UpdateSightReactions( void );
	void	TurnHostile( CBasePlayer *pBetrayer );
	bool	CatchUpTo( CBasePlayer *pPlayer );
	bool	CategoryReady( const char *pszCategory, float flCooldown );

	CAI_FollowBehavior	m_FollowBehavior;

	bool	m_bHostile;
	bool	m_bWantFollow;
	bool	m_bGreeted;
	int		m_nPlayerHits;
	int		m_iLastHitGroup;

	// speech
	const TBMGVoiceClip_t *m_pCurClip;
	float	m_flSpeechStart;
	float	m_flSpeechEnd;
	int		m_iNextCaption;
	float	m_flNextIdleTalk;
	float	m_flNextAnyLine;
	LocalFlexController_t m_iJawFlex;

	// player tracking
	Vector	m_vecLastPlayerPos;
	float	m_flPlayerStillSince;
	float	m_flLastSawPlayer;
	bool	m_bMissedPlayer;
	float	m_flLastMovedTime;
	Vector	m_vecLastMyPos;
	float	m_flNextDirections;

	// memory of seen NPC classes (classname pool string -> time)
	string_t m_SeenClass[ BROTHER_MAX_SEEN ];
	float	 m_flSeenTime[ BROTHER_MAX_SEEN ];
	int		 m_nSeen;
	bool	 m_bWasInCombat;
	float	 m_flCombatEndTime;

	CUtlDict< float, int > m_CategoryCooldown;
	CUtlDict< float, int > m_ClipCooldown;
};

BEGIN_DATADESC( CNPC_GrigoriBrother )
	DEFINE_FIELD( m_bHostile, FIELD_BOOLEAN ),
	DEFINE_FIELD( m_bWantFollow, FIELD_BOOLEAN ),
	DEFINE_FIELD( m_nPlayerHits, FIELD_INTEGER ),
END_DATADESC()

LINK_ENTITY_TO_CLASS( npc_grigori_brother, CNPC_GrigoriBrother );
LINK_ENTITY_TO_CLASS( npc_grigori_brother_hostile, CNPC_GrigoriBrother );

CNPC_GrigoriBrother::CNPC_GrigoriBrother()
	: m_FollowBehavior( AI_FollowParams_t( AIF_SIMPLE, true ) )
{
	m_bHostile = false;
	m_bWantFollow = true;
	m_bGreeted = false;
	m_nPlayerHits = 0;
	m_iLastHitGroup = HITGROUP_GENERIC;
	m_pCurClip = NULL;
	m_flSpeechStart = m_flSpeechEnd = 0.0f;
	m_iNextCaption = 0;
	m_flNextIdleTalk = 0.0f;
	m_flNextAnyLine = 0.0f;
	m_iJawFlex = LocalFlexController_t( -1 );
	m_flPlayerStillSince = 0.0f;
	m_flLastSawPlayer = 0.0f;
	m_bMissedPlayer = false;
	m_flLastMovedTime = 0.0f;
	m_flNextDirections = 0.0f;
	m_nSeen = 0;
	m_bWasInCombat = false;
	m_flCombatEndTime = 0.0f;
}

void CNPC_GrigoriBrother::Precache( void )
{
	BaseClass::Precache();
	for ( int c = 0; c < ARRAYSIZE( s_TBMGBrotherVoice ); ++c )
	{
		for ( int i = 0; i < s_TBMGBrotherVoice[c].nClips; ++i )
		{
			PrecacheSound( s_TBMGBrotherVoice[c].clips[i].file );
		}
	}
}

void CNPC_GrigoriBrother::Spawn( void )
{
	Precache();
	m_bHostile = FClassnameIs( this, "npc_grigori_brother_hostile" );
	BaseClass::Spawn();

	SetHealth( m_bHostile ? 180 : 250 );
	SetMaxHealth( GetHealth() );
	m_iJawFlex = FindFlexController( "jaw_drop" );
	m_bWantFollow = !m_bHostile && tbmg_brother_follow.GetBool();
	m_flNextIdleTalk = gpGlobals->curtime + RandomFloat( 8.0f, 14.0f );
	m_flLastMovedTime = gpGlobals->curtime;
	m_vecLastMyPos = GetAbsOrigin();
	m_flLastSawPlayer = gpGlobals->curtime;
	m_flNextDirections = gpGlobals->curtime + 45.0f;

	if ( m_bHostile )
	{
		AddClassRelationship( CLASS_PLAYER, D_HT, 0 );
		AddClassRelationship( CLASS_PLAYER_ALLY, D_HT, 0 );
		AddClassRelationship( CLASS_PLAYER_ALLY_VITAL, D_HT, 0 );
		AddClassRelationship( CLASS_CITIZEN_REBEL, D_HT, 0 );
	}
}

bool CNPC_GrigoriBrother::CreateBehaviors( void )
{
	AddBehavior( &m_FollowBehavior );
	return BaseClass::CreateBehaviors();
}

Class_T CNPC_GrigoriBrother::Classify( void )
{
	return m_bHostile ? CLASS_METROPOLICE : CLASS_PLAYER_ALLY_VITAL;
}

CBasePlayer *CNPC_GrigoriBrother::GetNearestPlayer( float *pflDist )
{
	CBasePlayer *pBest = NULL;
	float flBest = FLT_MAX;
	for ( int i = 1; i <= gpGlobals->maxClients; ++i )
	{
		CBasePlayer *pPlayer = UTIL_PlayerByIndex( i );
		if ( !pPlayer || !pPlayer->IsAlive() )
			continue;
		float d = pPlayer->GetAbsOrigin().DistTo( GetAbsOrigin() );
		if ( d < flBest )
		{
			flBest = d;
			pBest = pPlayer;
		}
	}
	if ( pflDist )
		*pflDist = flBest;
	return pBest;
}

//-----------------------------------------------------------------------------
// Speech
//-----------------------------------------------------------------------------
bool CNPC_GrigoriBrother::CategoryReady( const char *pszCategory, float flCooldown )
{
	int idx = m_CategoryCooldown.Find( pszCategory );
	if ( idx != m_CategoryCooldown.InvalidIndex() && gpGlobals->curtime < m_CategoryCooldown[idx] )
		return false;
	if ( idx == m_CategoryCooldown.InvalidIndex() )
		idx = m_CategoryCooldown.Insert( pszCategory, 0.0f );
	m_CategoryCooldown[idx] = gpGlobals->curtime + flCooldown;
	return true;
}

bool CNPC_GrigoriBrother::SayCategory( const char *pszCategory, bool bImportant )
{
	if ( !IsAlive() )
		return false;

	const bool bSpeaking = m_pCurClip && gpGlobals->curtime < m_flSpeechEnd;
	if ( bSpeaking && !bImportant )
		return false;
	if ( !bImportant && gpGlobals->curtime < m_flNextAnyLine )
		return false;

	const TBMGVoiceCategory_t *pCat = Brother_FindCategory( pszCategory );
	if ( !pCat || pCat->nClips <= 0 )
		return false;

	// Pick a clip that wasn't played recently (fall back to any).
	int iPick = -1;
	int nTries = pCat->nClips * 2;
	while ( nTries-- > 0 )
	{
		int i = RandomInt( 0, pCat->nClips - 1 );
		int c = m_ClipCooldown.Find( pCat->clips[i].file );
		if ( c == m_ClipCooldown.InvalidIndex() || gpGlobals->curtime >= m_ClipCooldown[c] )
		{
			iPick = i;
			break;
		}
	}
	if ( iPick < 0 )
	{
		if ( !bImportant )
			return false;
		iPick = RandomInt( 0, pCat->nClips - 1 );
	}

	if ( bSpeaking && m_pCurClip )
	{
		StopSound( m_pCurClip->file );
	}

	const TBMGVoiceClip_t *pClip = &pCat->clips[iPick];
	int c = m_ClipCooldown.Find( pClip->file );
	if ( c == m_ClipCooldown.InvalidIndex() )
		c = m_ClipCooldown.Insert( pClip->file, 0.0f );
	m_ClipCooldown[c] = gpGlobals->curtime + BROTHER_CLIP_COOLDOWN;

	CPASAttenuationFilter filter( this, SNDLVL_80dB );
	EmitSound_t ep;
	ep.m_nChannel = CHAN_VOICE;
	ep.m_pSoundName = pClip->file;
	ep.m_flVolume = 1.0f;
	ep.m_SoundLevel = SNDLVL_80dB;
	ep.m_nPitch = PITCH_NORM;
	EmitSound( filter, entindex(), ep );

	m_pCurClip = pClip;
	m_flSpeechStart = gpGlobals->curtime;
	m_flSpeechEnd = gpGlobals->curtime + pClip->duration;
	m_flNextAnyLine = m_flSpeechEnd + BROTHER_GLOBAL_GAP;
	m_iNextCaption = 0;

	// Keep stock monk response-rule speech out of the way while we talk.
	if ( GetExpresser() )
		GetExpresser()->BlockSpeechUntil( m_flSpeechEnd + 2.0f );
	return true;
}

void CNPC_GrigoriBrother::ShowCaption( const char *pszText, float flHold )
{
	if ( !tbmg_brother_captions.GetBool() )
		return;

	hudtextparms_t tp;
	memset( &tp, 0, sizeof( tp ) );
	tp.x = -1.0f;
	tp.y = 0.80f;
	tp.effect = 0;
	tp.r1 = 255; tp.g1 = 220; tp.b1 = 130; tp.a1 = 255;
	tp.r2 = 255; tp.g2 = 255; tp.b2 = 255; tp.a2 = 255;
	tp.fadeinTime = 0.05f;
	tp.fadeoutTime = 0.4f;
	tp.holdTime = flHold;
	tp.channel = 3;

	char szLine[512];
	Q_snprintf( szLine, sizeof( szLine ), "%s: %s", m_bHostile ? "Father Brother (Hostile)" : "Father's Brother", pszText );

	for ( int i = 1; i <= gpGlobals->maxClients; ++i )
	{
		CBasePlayer *pPlayer = UTIL_PlayerByIndex( i );
		if ( pPlayer && pPlayer->GetAbsOrigin().DistTo( GetAbsOrigin() ) <= BROTHER_CAPTION_RADIUS )
		{
			UTIL_HudMessage( pPlayer, tp, szLine );
		}
	}
}

void CNPC_GrigoriBrother::UpdateSpeech( void )
{
	if ( !m_pCurClip )
		return;

	const float t = gpGlobals->curtime - m_flSpeechStart;
	if ( t > m_pCurClip->duration + 0.1f )
	{
		if ( m_iJawFlex >= 0 )
			SetFlexWeight( m_iJawFlex, 0.0f );
		m_pCurClip = NULL;
		return;
	}

	// Lip-sync from the 10 Hz amplitude envelope (digits 0-9).
	if ( m_iJawFlex >= 0 && m_pCurClip->lipsync )
	{
		const int len = Q_strlen( m_pCurClip->lipsync );
		const int i = (int)( t * 10.0f );
		float w = 0.0f;
		if ( i >= 0 && i < len )
		{
			w = ( m_pCurClip->lipsync[i] - '0' ) / 9.0f;
		}
		SetFlexWeight( m_iJawFlex, clamp( w * 0.85f, 0.0f, 1.0f ) );
	}

	while ( m_iNextCaption < m_pCurClip->nCaptions && t >= m_pCurClip->captions[m_iNextCaption].delay )
	{
		const TBMGVoiceCaption_t &cap = m_pCurClip->captions[m_iNextCaption];
		ShowCaption( cap.text, MAX( 1.0f, cap.duration - 0.2f ) );
		++m_iNextCaption;
	}
}

//-----------------------------------------------------------------------------
// Following
//-----------------------------------------------------------------------------
void CNPC_GrigoriBrother::SetFollowing( CBasePlayer *pPlayer, bool bFollow, bool bSpeak )
{
	if ( m_bHostile )
		return;

	m_bWantFollow = bFollow;
	if ( bFollow && pPlayer )
	{
		m_FollowBehavior.SetFollowTarget( pPlayer );
		if ( bSpeak )
			SayCategory( RandomInt( 0, 1 ) ? "follow_me" : "follow_accepted", true );
	}
	else
	{
		m_FollowBehavior.SetFollowTarget( NULL );
		if ( bSpeak )
			SayCategory( "wait_here", true );
	}
}

bool CNPC_GrigoriBrother::CatchUpTo( CBasePlayer *pPlayer )
{
	if ( !g_pBigAINet || !pPlayer )
		return false;

	// Reappear on a walkable node near the player but out of their sight, so it never looks like a teleport.
	const Vector vPlayer = pPlayer->GetAbsOrigin();
	Vector vForward;
	pPlayer->EyeVectors( &vForward );
	int iBest = -1;
	float flBestScore = FLT_MAX;
	for ( int i = 0; i < g_pBigAINet->NumNodes(); ++i )
	{
		CAI_Node *pNode = g_pBigAINet->GetNode( i );
		if ( !pNode || pNode->GetType() != NODE_GROUND )
			continue;
		Vector v = pNode->GetPosition( GetHullType() );
		float d = v.DistTo( vPlayer );
		if ( d < 250.0f || d > 900.0f )
			continue;
		Vector vTo = v - vPlayer;
		VectorNormalize( vTo );
		float flFacing = DotProduct( vTo, vForward );
		trace_t tr;
		UTIL_TraceLine( pPlayer->EyePosition(), v + Vector( 0, 0, 48 ), MASK_OPAQUE, pPlayer, COLLISION_GROUP_NONE, &tr );
		const bool bVisible = ( tr.fraction >= 1.0f );
		float score = d + ( bVisible ? 4000.0f : 0.0f ) + flFacing * 600.0f;
		if ( score < flBestScore )
		{
			flBestScore = score;
			iBest = i;
		}
	}
	if ( iBest < 0 )
		return false;

	Vector vDest = g_pBigAINet->GetNode( iBest )->GetPosition( GetHullType() ) + Vector( 0, 0, 4 );
	trace_t tr;
	UTIL_TraceHull( vDest, vDest, WorldAlignMins(), WorldAlignMaxs(), MASK_NPCSOLID, this, COLLISION_GROUP_NONE, &tr );
	if ( tr.startsolid )
		return false;

	Teleport( &vDest, NULL, &vec3_origin );
	GetNavigator()->ClearGoal();
	ClearSchedule( "Father Brother caught up with the player" );
	return true;
}

void CNPC_GrigoriBrother::UpdateFollowing( CBasePlayer *pPlayer, float flDist )
{
	if ( m_bHostile || !pPlayer )
		return;

	if ( m_bWantFollow && m_FollowBehavior.GetFollowTarget() != pPlayer )
	{
		m_FollowBehavior.SetFollowTarget( pPlayer );
	}

	if ( !m_bWantFollow )
		return;

	// Moving check (for "I'm stuck" + relocation).
	if ( GetAbsOrigin().DistToSqr( m_vecLastMyPos ) > 24.0f * 24.0f )
	{
		m_vecLastMyPos = GetAbsOrigin();
		m_flLastMovedTime = gpGlobals->curtime;
	}

	const bool bPlayerSeesMe = pPlayer->FVisible( this, MASK_OPAQUE );
	if ( flDist > BROTHER_CATCHUP_DIST && !bPlayerSeesMe )
	{
		CatchUpTo( pPlayer );
		return;
	}

	if ( flDist > 380.0f && gpGlobals->curtime - m_flLastMovedTime > 5.0f && !GetEnemy() )
	{
		if ( CategoryReady( "npc_stuck", 28.0f ) )
			SayCategory( "npc_stuck" );
		if ( gpGlobals->curtime - m_flLastMovedTime > 13.0f && !bPlayerSeesMe )
		{
			CatchUpTo( pPlayer );
			m_flLastMovedTime = gpGlobals->curtime;
		}
	}
	else if ( flDist > 700.0f && pPlayer->GetAbsVelocity().Length2D() > 220.0f && CategoryReady( "catching_up", 16.0f ) )
	{
		SayCategory( "catching_up" );
	}
}

//-----------------------------------------------------------------------------
// Directions: point the player toward a place they haven't been yet.
//-----------------------------------------------------------------------------
static CUtlVector< EHANDLE > s_BrotherVisitedPOIs;

static const char *s_BrotherPOIClasses[] =
{
	"item_ammo_crate", "item_healthcharger", "item_suitcharger", "prop_vehicle_jeep",
	"prop_vehicle_airboat", "ent_tbmg_atm", "ent_tbmg_shop_building", "ent_tbmg_hotdog_stand",
};

void CNPC_GrigoriBrother::GiveDirections( CBasePlayer *pPlayer, bool bAsked )
{
	if ( !pPlayer )
		return;

	// Mark anything the player is standing near as visited.
	CBaseEntity *pBest = NULL;
	float flBestDist = FLT_MAX;
	for ( int c = 0; c < ARRAYSIZE( s_BrotherPOIClasses ); ++c )
	{
		for ( CBaseEntity *p = gEntList.FindEntityByClassname( NULL, s_BrotherPOIClasses[c] ); p; p = gEntList.FindEntityByClassname( p, s_BrotherPOIClasses[c] ) )
		{
			float d = p->GetAbsOrigin().DistTo( pPlayer->GetAbsOrigin() );
			EHANDLE h = p;
			if ( d < BROTHER_POI_VISITED_DIST )
			{
				if ( s_BrotherVisitedPOIs.Find( h ) == s_BrotherVisitedPOIs.InvalidIndex() )
					s_BrotherVisitedPOIs.AddToTail( h );
				continue;
			}
			if ( s_BrotherVisitedPOIs.Find( h ) != s_BrotherVisitedPOIs.InvalidIndex() )
				continue;
			if ( d < flBestDist && d > 500.0f )
			{
				flBestDist = d;
				pBest = p;
			}
		}
	}

	// Nothing interesting left: send them toward the fight (nearest live enemy NPC), or just keep moving.
	if ( !pBest )
	{
		CAI_BaseNPC **ppAIs = g_AI_Manager.AccessAIs();
		for ( int i = 0; i < g_AI_Manager.NumAIs(); ++i )
		{
			CAI_BaseNPC *pNPC = ppAIs[i];
			if ( !pNPC || pNPC == this || !pNPC->IsAlive() || pNPC->IRelationType( pPlayer ) != D_HT )
				continue;
			float d = pNPC->GetAbsOrigin().DistTo( pPlayer->GetAbsOrigin() );
			if ( d > 600.0f && d < flBestDist )
			{
				flBestDist = d;
				pBest = pNPC;
			}
		}
	}

	if ( !pBest )
	{
		SayCategory( "keep_moving", bAsked );
		return;
	}

	Vector vTo = pBest->GetAbsOrigin() - pPlayer->EyePosition();
	const float flHeight = vTo.z;
	QAngle angTo;
	VectorAngles( vTo, angTo );
	float flYawDelta = UTIL_AngleDiff( angTo.y, pPlayer->EyeAngles().y ); // +left / -right

	const char *pszCat;
	if ( flHeight > 220.0f && fabsf( flYawDelta ) < 60.0f )
		pszCat = "dir_up";
	else if ( flHeight < -220.0f && fabsf( flYawDelta ) < 60.0f )
		pszCat = "dir_down";
	else if ( fabsf( flYawDelta ) <= 35.0f )
		pszCat = RandomInt( 0, 1 ) ? "dir_ahead" : "dir_there";
	else if ( fabsf( flYawDelta ) >= 140.0f )
		pszCat = "dir_back";
	else
		pszCat = ( flYawDelta > 0.0f ) ? "dir_left" : "dir_right";

	if ( SayCategory( pszCat, bAsked ) )
	{
		AddLookTarget( pBest, 1.0f, 4.0f );
		char szHint[128];
		Q_snprintf( szHint, sizeof( szHint ), "(%s - %d m)", pBest->GetClassname(), (int)( flBestDist * 0.0254f ) );
		hudtextparms_t tp;
		memset( &tp, 0, sizeof( tp ) );
		tp.x = -1.0f; tp.y = 0.86f;
		tp.r1 = 200; tp.g1 = 200; tp.b1 = 200; tp.a1 = 220;
		tp.fadeinTime = 0.1f; tp.fadeoutTime = 0.5f; tp.holdTime = 3.0f; tp.channel = 4;
		UTIL_HudMessage( pPlayer, tp, szHint );
	}
}

//-----------------------------------------------------------------------------
// Idle talk & reactions
//-----------------------------------------------------------------------------
void CNPC_GrigoriBrother::UpdateIdleTalk( CBasePlayer *pPlayer, float flDist )
{
	if ( !pPlayer )
		return;

	// Greeting the first time he sees the player.
	if ( !m_bGreeted && flDist < 900.0f && FVisible( pPlayer ) )
	{
		m_bGreeted = true;
		SayCategory( m_bHostile ? "combat_taunt" : "follow_accepted", true );
		return;
	}

	// Player standing still.
	if ( pPlayer->GetAbsOrigin().DistToSqr( m_vecLastPlayerPos ) > 32.0f * 32.0f )
	{
		m_vecLastPlayerPos = pPlayer->GetAbsOrigin();
		m_flPlayerStillSince = gpGlobals->curtime;
	}

	// Lost / found the player.
	const bool bSeesPlayer = flDist < 2600.0f && FVisible( pPlayer );
	if ( bSeesPlayer )
	{
		if ( m_bMissedPlayer )
		{
			SayCategory( gpGlobals->curtime - m_flLastSawPlayer > 75.0f ? "player_long_absence" : "player_found", true );
			m_bMissedPlayer = false;
		}
		m_flLastSawPlayer = gpGlobals->curtime;
	}
	else if ( !m_bMissedPlayer && gpGlobals->curtime - m_flLastSawPlayer > 35.0f )
	{
		m_bMissedPlayer = true;
		SayCategory( "player_missing" );
	}

	if ( m_bHostile || GetEnemy() )
		return;

	// Post-combat relief.
	if ( m_bWasInCombat && gpGlobals->curtime - m_flCombatEndTime > 5.0f )
	{
		m_bWasInCombat = false;
		if ( CategoryReady( "post_combat", 45.0f ) )
			SayCategory( RandomInt( 0, 2 ) == 0 ? "relieved_player_alive" : "post_combat" );
		return;
	}

	// Reload reminder.
	CBaseCombatWeapon *pWpn = pPlayer->GetActiveWeapon();
	if ( pWpn && pWpn->UsesClipsForAmmo1() && pWpn->Clip1() == 0 && pPlayer->GetAmmoCount( pWpn->GetPrimaryAmmoType() ) > 0 && CategoryReady( "reload_reminder", 35.0f ) )
	{
		SayCategory( "reload_reminder" );
		return;
	}

	// Directions when the player has been standing around.
	if ( tbmg_brother_directions.GetBool() && gpGlobals->curtime >= m_flNextDirections && gpGlobals->curtime - m_flPlayerStillSince > 25.0f && flDist < 900.0f )
	{
		m_flNextDirections = gpGlobals->curtime + 60.0f;
		GiveDirections( pPlayer, false );
		return;
	}

	// Impatient.
	if ( gpGlobals->curtime - m_flPlayerStillSince > 30.0f && CategoryReady( "idle_impatient", 35.0f ) )
	{
		SayCategory( "idle_impatient" );
		return;
	}

	const float flChatty = tbmg_brother_chatty.GetFloat();
	if ( flChatty <= 0.0f || gpGlobals->curtime < m_flNextIdleTalk )
		return;
	m_flNextIdleTalk = gpGlobals->curtime + RandomFloat( 18.0f, 34.0f ) / flChatty;

	if ( flDist > BROTHER_CAPTION_RADIUS )
		return;

	static const char *s_IdleCats[] = { "monologue", "monologue", "monologue_short", "idle_friendly", "careful" };
	SayCategory( s_IdleCats[ RandomInt( 0, ARRAYSIZE( s_IdleCats ) - 1 ) ] );
}

void CNPC_GrigoriBrother::UpdateSightReactions( void )
{
	if ( !GetSenses() )
		return;

	if ( GetEnemy() )
	{
		m_bWasInCombat = true;
		m_flCombatEndTime = gpGlobals->curtime;
		if ( CategoryReady( "combat_taunt", 20.0f / MAX( 0.25f, tbmg_brother_chatty.GetFloat() ) ) && RandomInt( 0, 2 ) == 0 )
		{
			SayCategory( m_bHostile ? "hostile_jokes" : "combat_taunt" );
		}
	}

	AISightIter_t iter;
	for ( CBaseEntity *pSeen = GetSenses()->GetFirstSeenEntity( &iter ); pSeen; pSeen = GetSenses()->GetNextSeenEntity( &iter ) )
	{
		if ( !pSeen->IsNPC() || pSeen == this || !pSeen->IsAlive() )
			continue;

		string_t iszClass = pSeen->m_iClassname;
		int iSlot = -1;
		for ( int i = 0; i < m_nSeen; ++i )
		{
			if ( m_SeenClass[i] == iszClass )
			{
				iSlot = i;
				break;
			}
		}
		if ( iSlot >= 0 && gpGlobals->curtime - m_flSeenTime[iSlot] < 180.0f )
		{
			m_flSeenTime[iSlot] = gpGlobals->curtime;
			continue;
		}
		if ( iSlot < 0 )
		{
			iSlot = ( m_nSeen < BROTHER_MAX_SEEN ) ? m_nSeen++ : RandomInt( 0, BROTHER_MAX_SEEN - 1 );
			m_SeenClass[iSlot] = iszClass;
		}
		m_flSeenTime[iSlot] = gpGlobals->curtime;

		const char *pszCat = NULL;
		const char *c = pSeen->GetClassname();
		if ( !Q_stricmp( c, "npc_metropolice" ) )			pszCat = "react_metrocop";
		else if ( !Q_stricmp( c, "npc_combine_s" ) )		pszCat = "react_combine";
		else if ( !Q_stricmp( c, "npc_combinegunship" ) || !Q_stricmp( c, "npc_helicopter" ) ) pszCat = "react_gunship";
		else if ( !Q_stricmp( c, "npc_manhack" ) )			pszCat = "react_manhacks";
		else if ( !Q_strnicmp( c, "npc_headcrab", 12 ) )	pszCat = "react_headcrab";
		else if ( !Q_stricmp( c, "npc_barnacle" ) )			pszCat = "react_barnacle";
		else if ( Q_stristr( c, "zombie" ) )				pszCat = RandomInt( 0, 1 ) ? "react_zombie" : "joke_zombies";
		else if ( !Q_stricmp( c, "npc_monk" ) )				pszCat = "react_monk";
		else if ( !Q_stricmp( c, "npc_citizen" ) )			pszCat = "react_civilian";
		else if ( IRelationType( pSeen ) == D_HT )			pszCat = "enemies_spotted";

		if ( pszCat && SayCategory( pszCat, IRelationType( pSeen ) == D_HT ) )
			break;
	}
}

void CNPC_GrigoriBrother::PrescheduleThink( void )
{
	BaseClass::PrescheduleThink();

	UpdateSpeech();

	float flDist = FLT_MAX;
	CBasePlayer *pPlayer = GetNearestPlayer( &flDist );

	UpdateFollowing( pPlayer, flDist );
	UpdateSightReactions();
	UpdateIdleTalk( pPlayer, flDist );

	if ( HasCondition( COND_HEAR_DANGER ) && CategoryReady( "grenade_danger", 6.5f ) )
	{
		SayCategory( "grenade_danger", true );
	}
}

//-----------------------------------------------------------------------------
// Damage, betrayal & use
//-----------------------------------------------------------------------------
void CNPC_GrigoriBrother::TraceAttack( const CTakeDamageInfo &info, const Vector &vecDir, trace_t *ptr, CDmgAccumulator *pAccumulator )
{
	m_iLastHitGroup = ptr ? ptr->hitgroup : HITGROUP_GENERIC;
	BaseClass::TraceAttack( info, vecDir, ptr, pAccumulator );
}

void CNPC_GrigoriBrother::TurnHostile( CBasePlayer *pBetrayer )
{
	if ( m_bHostile )
		return;
	m_bHostile = true;
	m_bWantFollow = false;
	m_FollowBehavior.SetFollowTarget( NULL );
	if ( pBetrayer )
	{
		AddEntityRelationship( pBetrayer, D_HT, 99 );
		SetEnemy( pBetrayer );
		UpdateEnemyMemory( pBetrayer, pBetrayer->GetAbsOrigin() );
	}
	SayCategory( "player_shot_followup", true );
}

int CNPC_GrigoriBrother::OnTakeDamage_Alive( const CTakeDamageInfo &info )
{
	CBaseEntity *pAttacker = info.GetAttacker();
	CTakeDamageInfo newInfo = info;

	if ( !m_bHostile && pAttacker && pAttacker->IsPlayer() )
	{
		++m_nPlayerHits;
		if ( m_nPlayerHits >= BROTHER_BETRAYAL_HITS )
		{
			TurnHostile( ToBasePlayer( pAttacker ) );
		}
		else
		{
			newInfo.ScaleDamage( 0.15f );
			if ( CategoryReady( "mad_player_shooting", 7.0f ) )
				SayCategory( "mad_player_shooting", true );
		}
	}
	else if ( CategoryReady( "injury", 7.5f ) )
	{
		switch ( m_iLastHitGroup )
		{
		case HITGROUP_HEAD:		SayCategory( "injury_head", true ); break;
		case HITGROUP_LEFTARM:
		case HITGROUP_RIGHTARM:	SayCategory( "injury_hand", true ); break;
		case HITGROUP_LEFTLEG:
		case HITGROUP_RIGHTLEG:	SayCategory( "injury_leg", true ); break;
		default:				SayCategory( RandomInt( 0, 1 ) ? "injury_general" : "combat_pain", true ); break;
		}
	}

	return BaseClass::OnTakeDamage_Alive( newInfo );
}

void CNPC_GrigoriBrother::Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{
	CBasePlayer *pPlayer = ToBasePlayer( pActivator );
	if ( !pPlayer || m_bHostile )
		return;

	// E toggles follow / wait here.
	SetFollowing( pPlayer, !m_bWantFollow, true );
}

void CNPC_GrigoriBrother::Event_Killed( const CTakeDamageInfo &info )
{
	if ( m_pCurClip )
		StopSound( m_pCurClip->file );
	if ( m_iJawFlex >= 0 )
		SetFlexWeight( m_iJawFlex, 0.0f );
	BaseClass::Event_Killed( info );
}

//-----------------------------------------------------------------------------
// Auto-spawn next to the player each map + console helpers
//-----------------------------------------------------------------------------
static float s_flBrotherAutoSpawnTime = -1.0f;

void TBMG_Brother_ResetForMap( void )
{
	s_flBrotherAutoSpawnTime = -1.0f;
	s_BrotherVisitedPOIs.Purge();
}

static CNPC_GrigoriBrother *TBMG_FindBrother( void )
{
	for ( CBaseEntity *p = gEntList.FindEntityByClassname( NULL, "npc_grigori_brother" ); p; p = gEntList.FindEntityByClassname( p, "npc_grigori_brother" ) )
	{
		if ( p->IsAlive() )
			return static_cast< CNPC_GrigoriBrother * >( p );
	}
	return NULL;
}

bool TBMG_IsPlayerFollower( CBaseEntity *pEnt )
{
	if ( !pEnt )
		return false;
	if ( FClassnameIs( pEnt, "npc_grigori_brother" ) )
	{
		CNPC_GrigoriBrother *pBrother = static_cast< CNPC_GrigoriBrother * >( pEnt );
		return !pBrother->IsHostileBrother();
	}
	CAI_BaseNPC *pNPC = pEnt->MyNPCPointer();
	return pNPC && pNPC->GetSquad() && !Q_stricmp( pNPC->GetSquad()->GetName(), PLAYER_SQUADNAME );
}

static CNPC_GrigoriBrother *TBMG_SpawnBrotherNear( CBasePlayer *pPlayer, bool bHostile )
{
	if ( !pPlayer )
		return NULL;

	Vector vForward;
	pPlayer->EyeVectors( &vForward );
	vForward.z = 0;
	VectorNormalize( vForward );

	// Try a few spots around the player, preferring beside/behind.
	static const float s_Angles[] = { 150.0f, -150.0f, 90.0f, -90.0f, 180.0f, 45.0f, -45.0f, 0.0f };
	for ( int i = 0; i < ARRAYSIZE( s_Angles ); ++i )
	{
		QAngle a( 0, pPlayer->EyeAngles().y + s_Angles[i], 0 );
		Vector vDir;
		AngleVectors( a, &vDir );
		Vector vPos = pPlayer->GetAbsOrigin() + vDir * 96.0f + Vector( 0, 0, 8 );
		trace_t tr;
		UTIL_TraceHull( vPos, vPos, NAI_Hull::Mins( HULL_HUMAN ), NAI_Hull::Maxs( HULL_HUMAN ), MASK_NPCSOLID, pPlayer, COLLISION_GROUP_NONE, &tr );
		if ( tr.startsolid || tr.allsolid )
			continue;

		CBaseEntity *pEnt = CreateEntityByName( bHostile ? "npc_grigori_brother_hostile" : "npc_grigori_brother" );
		if ( !pEnt )
			return NULL;
		pEnt->SetAbsOrigin( vPos );
		pEnt->SetAbsAngles( QAngle( 0, a.y + 180.0f, 0 ) );
		pEnt->KeyValue( "additionalequipment", "weapon_shotgun" );
		pEnt->AddSpawnFlags( SF_NPC_FALL_TO_GROUND | SF_NPC_ALWAYSTHINK );
		DispatchSpawn( pEnt );
		pEnt->Activate();

		CNPC_GrigoriBrother *pBrother = static_cast< CNPC_GrigoriBrother * >( pEnt );
		if ( !bHostile )
			pBrother->SetFollowing( pPlayer, tbmg_brother_follow.GetBool(), false );
		return pBrother;
	}
	return NULL;
}

void TBMG_Brother_Think( void )
{
	if ( !tbmg_brother_autospawn.GetBool() || s_flBrotherAutoSpawnTime == -2.0f )
		return;

	CBasePlayer *pPlayer = UTIL_PlayerByIndex( 1 );
	if ( !pPlayer || !pPlayer->IsAlive() )
		return;

	if ( s_flBrotherAutoSpawnTime < 0.0f )
	{
		s_flBrotherAutoSpawnTime = gpGlobals->curtime + 2.5f; // let the map settle first
		return;
	}
	if ( gpGlobals->curtime < s_flBrotherAutoSpawnTime )
		return;

	s_flBrotherAutoSpawnTime = -2.0f; // once per map
	if ( !TBMG_FindBrother() )
		TBMG_SpawnBrotherNear( pPlayer, false );
}

CON_COMMAND( tbmg_brother_spawn, "Spawn Father Brother next to you, following you." )
{
	CBasePlayer *pPlayer = UTIL_GetCommandClient();
	if ( !pPlayer ) pPlayer = UTIL_PlayerByIndex( 1 );
	TBMG_SpawnBrotherNear( pPlayer, false );
}

CON_COMMAND( tbmg_brother_spawn_hostile, "Spawn a hostile Father Brother next to you." )
{
	CBasePlayer *pPlayer = UTIL_GetCommandClient();
	if ( !pPlayer ) pPlayer = UTIL_PlayerByIndex( 1 );
	TBMG_SpawnBrotherNear( pPlayer, true );
}

CON_COMMAND( tbmg_brother_where, "Ask Father Brother where to go." )
{
	CBasePlayer *pPlayer = UTIL_GetCommandClient();
	if ( !pPlayer ) pPlayer = UTIL_PlayerByIndex( 1 );
	CNPC_GrigoriBrother *pBrother = TBMG_FindBrother();
	if ( pBrother )
		pBrother->GiveDirections( pPlayer, true );
	else
		Msg( "[TBMG] Father Brother isn't here. Use tbmg_brother_spawn.\n" );
}

CON_COMMAND( tbmg_brother_follow_toggle, "Tell Father Brother to follow you / wait here." )
{
	CBasePlayer *pPlayer = UTIL_GetCommandClient();
	if ( !pPlayer ) pPlayer = UTIL_PlayerByIndex( 1 );
	CNPC_GrigoriBrother *pBrother = TBMG_FindBrother();
	if ( pBrother )
		pBrother->SetFollowing( pPlayer, !pBrother->IsFollowingPlayer(), true );
}
