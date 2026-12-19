// LM002. Only change the rules of the nine-site West Zagoria world.
class DPF_WZRules
{
 static bool Active()
 {
  return GetGame() && GetGame().GetWorld() && GetGame().GetWorld().FindEntityByName("DPF_Arsenal_US") && GetGame().GetWorld().FindEntityByName("Strategic_05");
 }

 static bool Objective(IEntity site)
 {
  if (!site) return false;
  switch (site.GetName())
  {
   case "FOB_01":
   case "FOB_02":
   case "Strategic_01":
   case "Strategic_02":
   case "Strategic_03":
   case "Strategic_04":
   case "Strategic_05":
    return Active();
  }
  return false;
 }
}

modded class SCR_AmbientPatrolSpawnPointComponent
{
 [Attribute("0")]
 protected bool m_bDPFSkipRegistration;

 override void OnPostInit(IEntity owner)
 {
  if (!m_bDPFSkipRegistration)
   super.OnPostInit(owner);
 }

 override void OnDelete(IEntity owner)
 {
  if (!m_bDPFSkipRegistration)
   super.OnDelete(owner);
 }
}

modded class SCR_CampaignMilitaryBaseManager
{
 static int s_DPFCounting;

 override void EvaluateControlPoints()
 {
  s_DPFCounting++;
  super.EvaluateControlPoints();
  s_DPFCounting--;
 }
}

modded class SCR_CampaignMilitaryBaseComponent
{
 int m_iDPFEvaluating;

 override bool IsValidTarget(notnull SCR_CampaignFaction faction)
 {
  if (DPF_WZRules.Objective(GetOwner()) && faction.IsPlayable())
   return GetFaction() != faction;

  return super.IsValidTarget(faction);
 }

 override bool IsHQRadioTrafficPossible(notnull SCR_CampaignFaction faction, SCR_ERadioCoverageStatus direction = SCR_ERadioCoverageStatus.RECEIVE)
 {
  if (direction == SCR_ERadioCoverageStatus.RECEIVE && (m_iDPFEvaluating > 0 || SCR_CampaignMilitaryBaseManager.s_DPFCounting > 0) && faction.IsPlayable() && DPF_WZRules.Objective(GetOwner()))
   return true;

  return super.IsHQRadioTrafficPossible(faction, direction);
 }
}

modded class SCR_CampaignSeizingComponent
{
 override protected void EvaluatePrevailingFaction()
 {
  SCR_CampaignMilitaryBaseComponent site = m_Base;
  if (site) site.m_iDPFEvaluating++;
  super.EvaluatePrevailingFaction();
  if (site) site.m_iDPFEvaluating--;
 }
}

modded class SCR_CharacterDamageManagerComponent
{
 override bool HijackDamageHandling(notnull BaseDamageContext damageContext)
 {
  if (damageContext.instigator)
  {
   int attacker = damageContext.instigator.GetInstigatorPlayerID();
   if (attacker > 0)
   {
    int victim = GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(GetOwner());
    if (victim > 0 && victim != attacker && DPF_WZRules.Active())
    {
     Faction side = SCR_FactionManager.SGetPlayerFaction(attacker);
     if (side && side == SCR_FactionManager.SGetPlayerFaction(victim))
      return true;
    }
   }
  }
  return super.HijackDamageHandling(damageContext);
 }
}
