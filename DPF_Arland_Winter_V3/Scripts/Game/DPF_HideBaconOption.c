// DPF scenario: disable only the optional Bacon arsenal interaction using the game's action API.
// This does not change any third-party mod resource or remove any dependency.
modded class SCR_ArsenalComponent
{
 override void OnPostInit(IEntity owner)
 {
  super.OnPostInit(owner);
  if(Replication.IsServer() && GetGame() && GetGame().GetCallqueue())
  {
   GetGame().GetCallqueue().CallLater(DPF_HideBaconOption,2000,false);
   GetGame().GetCallqueue().CallLater(DPF_HideBaconOption,8000,false);
  }
 }
 protected void DPF_HideBaconOption()
 {
  if(!Replication.IsServer() || !DPF_AVRules.Active())return;
  IEntity entity=GetOwner();
  if(!entity)return;
  ActionsManagerComponent manager=ActionsManagerComponent.Cast(entity.FindComponent(ActionsManagerComponent));
  if(!manager)return;
  array<BaseUserAction> actions={};
  manager.GetActionsList(actions);
  foreach(BaseUserAction action:actions)
  {
   if(!action || action.Type().ToString()!="Bacon_GunBuilderOpenAction" || action.WasDisabledByServer())continue;
   action.SetActionEnabled_S(false);
   Print(string.Format("DPF_BACON_MENU: disabled=%1 actions=%2",action.WasDisabledByServer(),actions.Count()));
  }
 }
}
