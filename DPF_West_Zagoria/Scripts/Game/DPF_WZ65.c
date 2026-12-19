#ifdef WORKBENCH
modded class SCR_GameModeCampaign
{
 protected int m_DPFTestStep;
 override void OnGameStart()
 {
  super.OnGameStart();
  if (GetGame().GetWorld().FindEntityByName("MOB_US") && GetGame().GetWorld().FindEntityByName("Strategic_05"))
  {
   Print("WZ65 start");
   GetGame().GetCallqueue().CallLater(DPFTest, 10000, false);
  }
 }
 protected void DPFTest()
 {
  if (GetGame().GetPlayerManager().GetPlayerCount()!=1) return;
  array<SCR_CampaignMilitaryBaseComponent> bases = {};
  GetBaseManager().GetBases(bases);
  SCR_CampaignFaction us = GetFactionByEnum(SCR_ECampaignFaction.OPFOR);
  SCR_CampaignFaction ru = GetFactionByEnum(SCR_ECampaignFaction.BLUFOR);
  ChimeraWorld world = GetGame().GetWorld();
  if (world.IsGameTimePaused()) world.PauseGameTime(false);
  WorldTimestamp now = world.GetServerTimestamp();
  float left = -1;
  if (us.GetVictoryTimestamp() != 0)
   left = us.GetVictoryTimestamp().DiffMilliseconds(now);
  PrintFormat("WZ65 step=%1 bases=%2 threshold=%3 timer=%4 held=%5 leftMs=%6",m_DPFTestStep,bases.Count(),GetControlPointTreshold(),GetVictoryTimer(),us.GetControlPointsHeld(),left);
  foreach (SCR_CampaignMilitaryBaseComponent base : bases)
  {
   string label = base.GetOwner().GetName();
   if (m_DPFTestStep == 0 || m_DPFTestStep == 4)
    PrintFormat("WZ65 %1 HQ=%2 CP=%3 owner=%4 radioUSSR=%5",label,base.IsHQ(),base.IsControlPoint(),base.GetCampaignFaction().GetFactionKey(),base.IsHQRadioTrafficPossible(us,SCR_ERadioCoverageStatus.RECEIVE));
   if (m_DPFTestStep == 0)
   {
    PrintFormat("WZ65 base=%1 origin=%2 targetUS=%3 targetUSSR=%4 radioUS=%5",label,base.GetOwner().GetOrigin(),base.IsValidTarget(ru),base.IsValidTarget(us),base.IsHQRadioTrafficPossible(ru));
    IEntity entity=base.GetOwner().GetChildren();
    while (entity)
    {
     SCR_AmbientPatrolSpawnPointComponent patrol=SCR_AmbientPatrolSpawnPointComponent.Cast(entity.FindComponent(SCR_AmbientPatrolSpawnPointComponent));
     if (patrol) PrintFormat("WZ65 patrol=%1 type=%2 spawned=%3",label,patrol.DPFType65(),patrol.GetIsSpawned());
     entity=entity.GetSibling();
    }
   }
   if (!base.IsControlPoint()) continue;
   if (m_DPFTestStep == 0 && label != "Strategic_05") base.SetFaction(us);
   if (label == "Strategic_05")
   {
    if (m_DPFTestStep == 1 || m_DPFTestStep == 3) base.SetFaction(us);
    if (m_DPFTestStep == 2) base.SetFaction(ru);
   }
  }
  m_DPFTestStep++;
  if (m_DPFTestStep < 52) GetGame().GetCallqueue().CallLater(DPFTest,10000,false);
 }
}
modded class SCR_AmbientPatrolSpawnPointComponent
{

 int DPFType65(){return m_eGroupType;}
}
#endif
