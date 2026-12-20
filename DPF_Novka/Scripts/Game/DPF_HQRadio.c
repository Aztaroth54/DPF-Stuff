// Preassigned HQs may skip the native faction-change callback at startup.
modded class SCR_GameModeCampaign
{
 override void OnGameStart()
 {
  super.OnGameStart();
  if (Replication.IsServer() && GetGame().GetWorld().FindEntityByName("DPF_Arsenal_US") && GetGame().GetWorld().FindEntityByName("DPF_Arsenal_USSR"))
   GetGame().GetCallqueue().CallLater(DPF_WZAlignRadios,5000,false);
 }

 protected void DPF_WZAlignRadios()
 {
  if (!GetGame() || !GetGame().GetFactionManager() || !Replication.IsServer()) return;
  DPF_WZAlignHQ("US","MOB_US");
  DPF_WZAlignHQ("USSR","MOB_USSR");
 }

 protected void DPF_WZAlignHQ(string side, string label)
 {
  SCR_CampaignFaction faction=SCR_CampaignFaction.Cast(GetGame().GetFactionManager().GetFactionByKey(side));
  if (!faction) return;
  SCR_CampaignMilitaryBaseComponent hq=faction.GetMainBase();
  if (!hq || !hq.IsHQ() || hq.GetFaction()!=faction || hq.GetOwner().GetName()!=label) return;
  SCR_CoverageRadioComponent radio=SCR_CoverageRadioComponent.Cast(hq.GetOwner().FindComponent(SCR_CoverageRadioComponent));
  if (radio && radio.GetEncryptionKey()!=faction.GetFactionRadioEncryptionKey())
   hq.ChangeRadioSettings(faction);
 }
}
