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

// Filter at the player's native interaction list as well. Unlike arsenal init,
// this runs whenever the player looks at an entity, including newly built boxes.
// No Bacon or WCS source, prefab, or dependency is modified.
class DPF_BaconMenu
{
 static bool IsBacon(BaseUserAction action)
 {
  return action && action.Type().ToString()=="Bacon_GunBuilderOpenAction";
 }

 static int FilterActions(array<BaseUserAction> actionsList, array<bool> canPerformList)
 {
  if(!actionsList || !canPerformList || actionsList.Count()!=canPerformList.Count())return 0;
  int removed=0;
  for(int i=actionsList.Count()-1;i>=0;i--)
  {
   if(!IsBacon(actionsList[i]) || !DPF_AVRules.Active())continue;
   actionsList.RemoveOrdered(i);
   canPerformList.RemoveOrdered(i);
   removed++;
  }
  return removed;
 }
}

modded class SCR_InteractionHandlerComponent
{
 override void AggregateActions(array<BaseUserAction> actionsList, array<bool> canPerformList)
 {
  DPF_BaconMenu.FilterActions(actionsList,canPerformList);
  super.AggregateActions(actionsList,canPerformList);
 }

 override void DoProcessInteraction(ChimeraCharacter user, UserActionContext context, BaseUserAction action, bool canPerform, bool performInput, float timeSlice, SCR_BaseInteractionDisplay display)
 {
  if(DPF_BaconMenu.IsBacon(action) && DPF_AVRules.Active())return;
  super.DoProcessInteraction(user,context,action,canPerform,performInput,timeSlice,display);
 }
}
