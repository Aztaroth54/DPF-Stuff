class DPF_SnowBadge
{
 // Same local, non-physical visual model as the static Workbench preview.
 static const ResourceName LOGO="{79EFDF9404BB48FF}Prefabs/DPF/SnowCamo/DPF_Logo.et";
 static void Apply(IEntity owner,string family)
 {
  if(!owner || !owner.GetPrefabData())return;
  string path=owner.GetPrefabData().GetPrefabName();path.ToLower();
  // Only decorative snow vehicles; supply trucks and logistics variants are not touched.

  vector pos;
  switch(family)
  {
   case "M151A2": pos="0.835 1.17 -1.26"; break;
   case "M998": pos="1.02 1.30 0.47"; break;
   case "LAV25": pos="1.27 1.60 0.5"; break;
   case "UAZ469": pos="0.88 1.17 0.28"; break;
   case "BRDM2": pos="1.05 1.57 0.50"; break;
   case "BTR70": pos="1.38 1.74 0.73"; break;
   case "S105": pos="0.84 0.91 0.25"; break;
   case "S1203": pos="0.94 1.25 0.4"; break;
   case "UAZ452": pos="1.10 1.37 0.25"; break;
   case "Hilux": pos="0.99 1.20 0.32"; break;
   case "M2A2": pos="1.82 1.89 -0.3"; break;
   case "M1A2": pos="1.91 1.52 -0.2"; break;
   case "K4386": pos="1.47 2.0 0.40"; break;
   case "T80": pos="1.82 1.25 -0.2"; break;
   case "MH6M": pos="0.78 0.94 -0.20"; break;
   case "Mi24": pos="1.14 1.65 0.35"; break;
   case "M923A1": pos="1.22 1.89 2.48"; break;
   case "Ural4320": pos="1.19 1.92 2.39"; break;
   case "UH1H": pos="1.39 1.23 0.40"; break;
   case "Mi8MT": pos="1.48 1.55 0.1"; break;
   default:return;
  }
  // Truck logos are projected onto the cab, never free-standing meshes.
  if(family=="M923A1" || family=="Ural4320")
  {
   bool right=ProjectTruckSide(owner,pos,1);
   bool left=ProjectTruckSide(owner,pos,-1);
   if(!right)Attach(owner,pos,-90);
   if(!left)Attach(owner,Vector(-pos[0],pos[1],pos[2]),90);
   return;
  }
  bool hasRight=false;bool hasLeft=false;
  IEntity child=owner.GetChildren();
  while(child)
  {
   if(child.GetVObject() && child.GetVObject().GetResourceName().Contains("DPF_Logo.xob"))
   {
    vector m[4];child.GetLocalTransform(m);
    if(m[3][0]>=0)hasRight=true;else hasLeft=true;
   }
   child=child.GetSibling();
  }
  if(!hasRight)Attach(owner,pos,-90);
  if(!hasLeft)Attach(owner,Vector(-pos[0],pos[1],pos[2]),90);
 }
 static bool ProjectTruckSide(IEntity owner,vector pos,float side)
 {
  vector start=owner.CoordToParent(Vector(side*1.65,pos[1],pos[2]));
  vector finish=owner.CoordToParent(Vector(side*0.70,pos[1],pos[2]));
  Decal d=GetGame().GetWorld().CreateDecal(owner,start,finish-start,0.01,0.95,0,0.39,1,"{3851C3AD1AC54378}Assets/DPF/SnowCamo/DPF_Hood_Logo.emat",0,ARGB(255,255,255,255));
  if(!d)
  {
   Print(string.Format("DPF_TRUCK_BADGE_PROJECTION_FAILED %1 side=%2",DPF_NoelGarlands.Family(owner),side));
   return false;
  }
  IEntity child=owner.GetChildren();
  while(child)
  {
   if(child.GetVObject() && child.GetVObject().GetResourceName().Contains("DPF_Logo.xob"))
   {
    vector m[4];child.GetLocalTransform(m);
    if(m[3][0]*side>=0)child.ClearFlags(EntityFlags.VISIBLE,false);
   }
   child=child.GetSibling();
  }
  Print(string.Format("DPF_TRUCK_BADGE_PROJECTED %1 side=%2 pos=%3",DPF_NoelGarlands.Family(owner),side,pos));
  return true;
 }
 static void Attach(IEntity owner,vector pos,float yaw)
 {
  if(DPF_NoelGarlands.IsCatalogMod(DPF_NoelGarlands.Family(owner)) || DPF_NoelGarlands.Family(owner)=="M923A1" || DPF_NoelGarlands.Family(owner)=="Ural4320")
  {
   float side=1; if(pos[0]<0)side=-1;
   pos=DPF_NoelGarlands.FitSurface(owner,pos,Vector(side,0,0),0.015);
  }
  Resource r=Resource.Load(LOGO);
  if(!r || !r.IsValid())return;
  EntitySpawnParams p=new EntitySpawnParams();p.TransformMode=ETransformMode.WORLD;
  owner.GetWorldTransform(p.Transform);
  IEntity decoration=GetGame().SpawnEntityPrefab(r,GetGame().GetWorld(),p);
  if(!decoration)return;
  float rad=yaw*Math.DEG2RAD;
  float c=Math.Cos(rad);float s=Math.Sin(rad);
  vector m[4];m[0]=Vector(c,0,-s);m[1]="0 1 0";m[2]=Vector(s,0,c);m[3]=pos;
  owner.AddChild(decoration,-1,EAddChildFlags.AUTO_TRANSFORM);
  decoration.SetLocalTransform(m);decoration.SetScale(1.5);decoration.Update();
  Print(string.Format("DPF_SIDE_BADGE %1 pos=%2",DPF_NoelGarlands.Family(owner),pos));
 }
}




