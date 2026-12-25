// DPF Christmas visuals only. These are local, non-physical children attached
// to the existing native visual model. No original material, paint, vehicle
// resource, network data, behavior, damage or simulation setting is changed.
class DPF_NoelGarlands
{
 static const ResourceName GARLAND = "{77FECB36CB104378}Prefabs/DPF/Noel/DPF_Garland.et";

 static string Family(IEntity owner)
 {
  if(!owner || !Vehicle.Cast(owner) || !owner.GetVObject())return "";
  string model=owner.GetVObject().GetResourceName();
  // Match exact native body resource GUIDs, also covers native-derived paint variants.
  if(model.Contains("6E1168054FC83085"))return "M151A2";
  if(model.Contains("B80903BACFCDCCB6"))return "UAZ469";
  if(model.Contains("5BB72C16BA48410B"))return "M998";
  if(model.Contains("DF7CF60669EFC7E5"))return "M923A1";
  if(model.Contains("06C865EC0B9277E5"))return "Ural4320";
  if(model.Contains("E1C4AFAABBCD61C5"))return "BRDM2";
  if(model.Contains("89447B8C503232EA"))return "BTR70";
  if(model.Contains("D068C619231F3342"))return "LAV25";
  if(model.Contains("C60D4F567F0A950D"))return "S105";
  if(model.Contains("A2621F5605582BB6"))return "S1203";
  if(model.Contains("261ED6D952588EF5"))return "T601";
  if(model.Contains("C984590B625B3528"))return "UAZ452";
  if(model.Contains("687C769000ECF1A3"))return "V2101";
  if(model.Contains("7FF449DB9ED11DB4"))return "UH1H";
  if(model.Contains("A6373BE246B5C482"))return "Mi8MT";
  if(model.Contains("CCAE6877E6EC8362"))return "Hilux";
  if(model.Contains("91BF5FBA910D7BC6"))return "M2A2";
  if(model.Contains("C18608A6EA32B935"))return "M1A2";
  if(model.Contains("AFE9E8BDA812C0DD"))return "MH6M";
  if(model.Contains("A302DA87201698EA"))return "K4386";
  if(model.Contains("6ACACBE71A7A0D21"))return "T80";
  if(model.Contains("DFA9B500B8A639D7"))return "Mi24";
  return "";
 }

 static bool IsCatalogMod(string family)
 {
  return family=="Hilux" || family=="M2A2" || family=="M1A2" || family=="MH6M" || family=="K4386" || family=="T80" || family=="Mi24";
 }
 // Refine cosmetic placement onto a nearby fixed exterior surface.
 // This does not change model geometry, collisions or any gameplay settings.
 static vector FitSurface(IEntity owner,vector pos,vector outward,float clearance)
 {
  TraceParam tr=new TraceParam();
  tr.Start=owner.CoordToParent(pos+outward*0.50);
  tr.End=owner.CoordToParent(pos-outward*0.50);
  tr.Flags=TraceFlags.ENTS;
  tr.Include=owner;
  float fraction=GetGame().GetWorld().TraceMove(tr,null);
  if(fraction<0.999 && fraction>=0)
  {
   vector fit=pos+outward*(0.50-fraction+clearance);
   Print(string.Format("DPF_DECOR_FIT %1 input=%2 fit=%3",Family(owner),pos,fit));
   return fit;
  }
  Print(string.Format("DPF_DECOR_NO_SURFACE %1 pos=%2",Family(owner),pos));
  return pos;
 }
 static IEntity Attach(IEntity owner, vector position, float yaw, float scale)
 {
  // Preserve the preview objects if the engine kept them on this rendering client.
  float angle=yaw*Math.DEG2RAD;
  vector outNormal=Vector(Math.Sin(angle),0,Math.Cos(angle));
  if(IsCatalogMod(Family(owner)))position=FitSurface(owner,position,outNormal,0.065);
  vector expected=position-outNormal*0.065;
  IEntity existing=owner.GetChildren();
  while(existing)
  {
   if(existing.GetVObject() && existing.GetVObject().GetResourceName().Contains("DPF_Garland.xob"))
   {
    vector local[4];existing.GetLocalTransform(local);
    if(vector.Distance(local[3],expected)<0.035) { existing.SetFlags(EntityFlags.PROXY,false);return existing; }
   }
   existing=existing.GetSibling();
  }
  Resource r=Resource.Load(GARLAND);
  if(!r || !r.IsValid())return null;
  EntitySpawnParams p=new EntitySpawnParams();
  p.TransformMode=ETransformMode.WORLD;
  owner.GetWorldTransform(p.Transform);
  IEntity decoration=GetGame().SpawnEntityPrefab(r,GetGame().GetWorld(),p);
  if(!decoration)return null;
  vector m[4];
  float rad=yaw*Math.DEG2RAD;
  float c=Math.Cos(rad);float s=Math.Sin(rad);
  m[0]=Vector(c,0,-s);m[1]="0 1 0";m[2]=Vector(s,0,c);m[3]=position - Vector(s,0,c)*0.065;
  owner.AddChild(decoration,-1,EAddChildFlags.AUTO_TRANSFORM);
  decoration.SetLocalTransform(m);
  decoration.SetFlags(EntityFlags.PROXY,false);
  decoration.SetScale(scale);
  decoration.Update();
  return decoration;
 }

 // Local display only: decorative bulbs must disappear with their parent,
 // and must not shine as detached points at a distance in the snow or fog.
 static void UpdateVisibility(IEntity owner,bool show)
 {
  if(!owner)return;
  IEntity child=owner.GetChildren();
  while(child)
  {
   if(child.GetVObject() && child.GetVObject().GetResourceName().Contains("DPF_Garland.xob"))
   {
    if(show)child.SetFlags(EntityFlags.VISIBLE,false);
    else child.ClearFlags(EntityFlags.VISIBLE,false);
   }
   child=child.GetSibling();
  }
 }
 static int Apply(IEntity owner, string family)
 {
  // Position in local coordinates: a strand across the bumper / fixed fuselage.
  // Never attach to moving rotor, door, wheel, turret or other moving part.
  // On the two existing winter supply trucks, use the fixed cargo bed
  // side rail and rear panel. All other truck variants stay unchanged.
  if(owner && owner.GetPrefabData())
  {
   string path=owner.GetPrefabData().GetPrefabName();path.ToLower();
   if(family=="M923A1" && path.Contains("dpfm923a1_transport_merdc_winter.et"))
   {
    int m=0;
    if(Attach(owner,"0 1.92 -4.565",180,1.42))m++;
    if(Attach(owner,"1.315 2.22 -1.72",90,2.38))m++;
    if(Attach(owner,"-1.315 2.22 -1.72",-90,2.38))m++;
    return m;
   }
   if(family=="Ural4320" && path.Contains("dpf_ural4320_ussr_transport_winter.et"))
   {
    int u=0;
    if(Attach(owner,"0 1.92 -3.845",180,1.42))u++;
    if(Attach(owner,"1.305 2.27 -1.40",90,2.18))u++;
    if(Attach(owner,"-1.305 2.27 -1.40",-90,2.18))u++;
    return u;
   }
  }
  vector pos;float scale=1;
  switch(family)
  {
   case "M151A2": pos="0 0.70 1.85";scale=0.90;break;
   case "UAZ469": pos="0 0.83 2.31";scale=1.00;break;
   case "M998": pos="0 0.68 2.26";scale=1.19;break;
   case "M923A1": pos="0 0.90 3.77";scale=1.42;break;
   case "Ural4320": pos="0 0.91 3.75";scale=1.42;break;
   case "BRDM2": pos="0 1.08 2.93";scale=0.95;break;
   case "BTR70": pos="0 1.22 3.60";scale=1.15;break;
   case "LAV25": pos="0 1.10 3.30";scale=1.00;break;
   case "S105": pos="0 0.57 2.20";scale=1.02;break;
   case "S1203": pos="0 0.64 2.25";scale=1.02;break;
   case "T601": pos="0 0.51 1.71";scale=0.87;break;
   case "UAZ452": pos="0 0.75 2.13";scale=1.10;break;
   case "V2101": pos="0 0.54 2.15";scale=0.96;break;
   case "Hilux":
    {
     int h=0;
     if(Attach(owner,"0 0.76 2.08",0,0.88))h++;
     if(Attach(owner,"1.02 0.89 -1.5",90,1.05))h++;
     if(Attach(owner,"-1.02 0.89 -1.5",-90,1.05))h++;
     return h;
    }
   case "M2A2":
    {
     int b=0;
     if(Attach(owner,"1.79 1.73 -0.5",90,1.55))b++;
     if(Attach(owner,"-1.79 1.73 -0.5",-90,1.55))b++;
     return b;
    }
   case "M1A2":
    {
     int a=0;
     if(Attach(owner,"1.87 1.40 -0.5",90,1.72))a++;
     if(Attach(owner,"-1.87 1.40 -0.5",-90,1.72))a++;
     return a;
    }
   case "K4386":
    {
     int k=0;
     if(Attach(owner,"0 1.04 3.13",0,1.1))k++;
     if(Attach(owner,"1.46 1.72 0",90,1.45))k++;
     if(Attach(owner,"-1.46 1.72 0",-90,1.45))k++;
     return k;
    }
   case "T80":
    {
     int t=0;
     if(Attach(owner,"1.76 1.12 -0.2",90,1.50))t++;
     if(Attach(owner,"-1.76 1.12 -0.2",-90,1.50))t++;
     return t;
    }
   case "MH6M":
    {
     int m=0;
     if(Attach(owner,"0.91 1.74 -0.25",90,0.75))m++;
     if(Attach(owner,"-0.91 1.74 -0.25",-90,0.75))m++;
     return m;
    }
   case "Mi24":
    {
     int x=0;
     if(Attach(owner,"1.14 2.38 0.3",90,1.15))x++;
     if(Attach(owner,"-1.14 2.38 0.3",-90,1.15))x++;
     return x;
    }
   case "UH1H":
    {
     int n=0;
     if(Attach(owner,"1.325 2.41 0.40",90,1.30))n++;
     if(Attach(owner,"-1.325 2.41 0.40",-90,1.30))n++;
     return n;
    }
   case "Mi8MT":
    {
     int n2=0;
     if(Attach(owner,"1.435 2.84 0.10",90,1.65))n2++;
     if(Attach(owner,"-1.435 2.84 0.10",-90,1.65))n2++;
     return n2;
    }
   default: return 0;
  }
  int count=0;
  if(family!="S105" && Attach(owner,pos,0,scale))count++;
  // Two additional short strands along the fixed body side panels.
  // Local visual entities only: no change to wheels, doors or vehicle components.
  vector side;
  float sideScale=1;
  switch(family)
  {
   case "M151A2": side="0.83 0.83 0.08";sideScale=1.05;break;
   case "UAZ469": side="1.01 0.87 0.50";sideScale=1.10;break;
   case "M998": side="1.18 0.66 0.0";sideScale=1.10;break;
   case "M923A1": side="1.48 1.32 2.45";sideScale=1.24;break;
   case "Ural4320": side="1.29 1.40 2.38";sideScale=1.22;break;
   case "BRDM2": side="1.25 1.43 0.45";sideScale=1.45;break;
   case "BTR70": side="1.35 1.53 0.65";sideScale=1.70;break;
   case "LAV25": side="1.34 1.42 0.65";sideScale=1.50;break;
   case "S105": side="0.87 0.58 0.15";sideScale=1.20;break;
   case "S1203": side="0.92 0.73 0.03";sideScale=1.40;break;
   case "T601": side="0.78 0.59 0.05";sideScale=1.04;break;
   case "UAZ452": side="1.07 0.78 0.0";sideScale=1.29;break;
   case "V2101": side="0.82 0.58 0.02";sideScale=1.20;break;
  }
  if(Attach(owner,side,90,sideScale))count++;
  if(Attach(owner,Vector(-side[0],side[1],side[2]),-90,sideScale))count++;
  // For the compact vehicles a second short string on the rear body.
  vector rear;
  switch(family)
  {
   case "M151A2": rear="0 0.68 -1.87";break;
   case "UAZ469": rear="0 0.72 -1.96";break;
   case "S105": rear="0 0.58 -2.17";break;
   case "S1203": rear="0 0.62 -2.25";break;
   case "T601": rear="0 0.56 -1.97";break;
   case "UAZ452": rear="0 0.75 -2.22";break;
   case "V2101": rear="0 0.55 -2.15";break;
   default:return count;
  }
  if(Attach(owner,rear,180,scale))count++;
  return count;
 }
}

// EditableVehicleComponent exists on native vehicles. Local cosmetic objects are
// recreated on each rendering client during entity initialization, including late loads.
modded class SCR_EditableVehicleComponent
{
 protected bool m_DPF_NoelAttached;

 override void OnPostInit(IEntity owner)
 {
  super.OnPostInit(owner);
  if(System.IsConsoleApp() || !GetGame() || !GetGame().GetCallqueue())return;
#ifdef WORKBENCH
  if(!GetGame().InPlayMode())return;
#endif
  GetGame().GetCallqueue().CallLater(DPF_AttachNoelGarlands,300,false);
  GetGame().GetCallqueue().CallLater(DPF_AttachNoelGarlands,2000,false);
 }

 protected void DPF_AttachNoelGarlands()
 {
  if(m_DPF_NoelAttached || !DPF_AVRules.Active())return;
  IEntity owner=GetOwner();
  string family=DPF_NoelGarlands.Family(owner);
  if(family.IsEmpty())return;
  DPF_CatalogSnowPaint.Apply(owner,family);
  int count=DPF_NoelGarlands.Apply(owner,family);
  m_DPF_NoelAttached=count>0;
  if(count>0) GetGame().GetCallqueue().CallLater(DPF_RefreshNoelVisibility,350,true);
  if(count>0)Print(string.Format("DPF_NOEL_GARLAND model=%1 attached=%2",family,count));
 }

 protected void DPF_RefreshNoelVisibility()
 {
  if(!GetGame())return;
  IEntity owner=GetOwner();
  if(!owner)return;
  PlayerController pc=GetGame().GetPlayerController();
  if(!pc)return;
  IEntity observer=pc.GetControlledEntity();
  if(!observer)return;
  bool show=(owner.GetFlags() & EntityFlags.VISIBLE)!=0 && vector.Distance(owner.GetOrigin(),observer.GetOrigin())<=45;
  DPF_NoelGarlands.UpdateVisibility(owner,show);
 }
 override void OnDelete(IEntity owner)
 {
  if(GetGame() && GetGame().GetCallqueue())
  {
   GetGame().GetCallqueue().Remove(DPF_AttachNoelGarlands);
   GetGame().GetCallqueue().Remove(DPF_RefreshNoelVisibility);
  }
  super.OnDelete(owner);
 }
}







