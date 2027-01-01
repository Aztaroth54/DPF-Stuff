// DPF game-only vehicle livery. Existing model, catalog, gameplay and garlands are unchanged.
class DPF_CatalogSnowPaint
{
 static int Side(IEntity owner,string family)
 {
  Vehicle v=Vehicle.Cast(owner);
  if(!v || !owner.GetPrefabData()) return 0;
  string path=owner.GetPrefabData().GetPrefabName();
  switch(path.Substring(1,16))
  {
   case "81B27F4E18104F40": return 1;
   case "48D7656623844E0C": return 1;
   case "0E41CA47170543AE": return 2;
   case "7ACDE3CCBD4341DA": return 2;
   case "01C808976121B514": return 1;
   case "09FAA26727335B73": return 1;
   case "1D468D99986C3D8C": return 1;
   case "237A0E5150CEAC25": return 1;
   case "24223D0679CDD612": return 1;
   case "2B68FE5A257A30B9": return 1;
   case "30AA20D82FD54EB4": return 1;
   case "352527C677A3CA93": return 1;
   case "3819B48B7A01C28F": return 1;
   case "3C1AC61784C2256B": return 1;
   case "3C4C25DF9E0D42C5": return 1;
   case "3CB1317F39FC2CED": return 1;
   case "40F6CF3A9CB8C453": return 1;
   case "4262F5BE8CCEF766": return 1;
   case "46075CD4C51625DA": return 1;
   case "4A3BB2D74B109644": return 1;
   case "530C53DC0D1EAA7F": return 1;
   case "57E29E12BE6143F7": return 1;
   case "59573F4FADE11F58": return 1;
   case "5B07620F0EA44174": return 1;
   case "5CFD8CB5C3E55A4E": return 1;
   case "61E565BBE3275B7F": return 1;
   case "64A6FBDFE8B337E3": return 1;
   case "6CBCFED99D654444": return 1;
   case "72C04A6EABC12143": return 1;
   case "7333329929FF13C7": return 1;
   case "78D60592AC346F63": return 1;
   case "7C56DD31E37B16EA": return 1;
   case "7D60BFDD42B2BE91": return 1;
   case "88B0FEA046B8DE9B": return 1;
   case "8C268E12E7EF4025": return 1;
   case "8D88065D32972F5B": return 1;
   case "9A97463D5DF4BC27": return 1;
   case "A0E788F2408C7A77": return 1;
   case "A972C28400CAB3E3": return 1;
   case "AF950919C81D91B4": return 1;
   case "B7278A4B181B484D": return 1;
   case "BCAEF8295AEAEBCA": return 1;
   case "C16B02E974234D22": return 1;
   case "CB44DD29F0A52249": return 1;
   case "D00D145619283A7B": return 1;
   case "D2341FD3E1CF3D21": return 1;
   case "DC8F33485B6C3F1D": return 1;
   case "E3A855256F43BD59": return 1;
   case "EA4EF9754C30446F": return 1;
   case "EA72BBA1D69360F8": return 1;
   case "EDFD2D4D40AAE666": return 1;
   case "F1161BEA1BD529F3": return 1;
   case "F381491924CEA6A0": return 1;
   case "FB1B72C26605FBE1": return 1;
  }
  Faction f=v.GetDefaultFaction();
  if(f && f.GetFactionKey()=="US")return 1;
  if(f && f.GetFactionKey()=="USSR")return 2;
  f=v.GetFaction();
  if(f && f.GetFactionKey()=="US")return 1;
  if(f && f.GetFactionKey()=="USSR")return 2;
  if(family=="M923A1" || family=="M998" || family=="M151A2" || family=="M2A2" || family=="LAV25" || family=="UH1H" || family=="MH6M")return 1;
  if(family=="Ural4320" || family=="UAZ469" || family=="BRDM2" || family=="BTR70" || family=="K4386" || family=="Mi24" || family=="Mi8MT" || family=="S105" || family=="S1203" || family=="UAZ452")return 2;
  if(family=="Hilux" && path.Contains("CD2A4814822701BD"))return 2;
  return 0;
 }
 static void Map(string family,bool nato,array<string> slots,array<ResourceName> mats)
 {
  switch(family)
  {
   case "Hilux":
    slots.Insert("base"); if(nato) mats.Insert("{0B39FDDC43024A00}Assets/DPF/FactionCamo/NATO_Hilux_1.emat"); else mats.Insert("{D9C200948E034E84}Assets/DPF/FactionCamo/USSR_Hilux_1.emat");
    slots.Insert("base_door"); if(nato) mats.Insert("{653633C703CA46BE}Assets/DPF/FactionCamo/NATO_Hilux_2.emat"); else mats.Insert("{17B827A959E94201}Assets/DPF/FactionCamo/USSR_Hilux_2.emat");
    break;
   case "K4386":
    slots.Insert("Hull_Mat"); if(nato) mats.Insert("{1087215AFD6F429D}Assets/DPF/FactionCamo/NATO_K4386_1.emat"); else mats.Insert("{745BD9288B7E41E7}Assets/DPF/FactionCamo/USSR_K4386_1.emat");
    slots.Insert("Hull_Parts_Mat"); if(nato) mats.Insert("{49CCC55C54CF4668}Assets/DPF/FactionCamo/NATO_K4386_2.emat"); else mats.Insert("{8BCEBFF1086D4D84}Assets/DPF/FactionCamo/USSR_K4386_2.emat");
    break;
   case "M2A2":
    slots.Insert("BODY"); if(nato) mats.Insert("{D1ABD8751CE94E29}Assets/DPF/FactionCamo/NATO_M2A2_1.emat"); else mats.Insert("{07966554618D42CE}Assets/DPF/FactionCamo/USSR_M2A2_1.emat");
    break;
   case "MH6M":
    slots.Insert("Body_1"); if(nato) mats.Insert("{B325CB7AE2384A0D}Assets/DPF/FactionCamo/NATO_MH6M_1.emat"); else mats.Insert("{ECB390228AE1444D}Assets/DPF/FactionCamo/USSR_MH6M_1.emat");
    slots.Insert("Body_2"); if(nato) mats.Insert("{0DEF71D9F8C0488E}Assets/DPF/FactionCamo/NATO_MH6M_2.emat"); else mats.Insert("{4432BD958FD14655}Assets/DPF/FactionCamo/USSR_MH6M_2.emat");
    break;
   case "Mi24":
    slots.Insert("ext1"); if(nato) mats.Insert("{7A5AEFA7B20E4AD2}Assets/DPF/FactionCamo/NATO_Mi24_1.emat"); else mats.Insert("{40667852B2D94DC0}Assets/DPF/FactionCamo/USSR_Mi24_1.emat");
    slots.Insert("ext2"); if(nato) mats.Insert("{DFDA6B57EBA64927}Assets/DPF/FactionCamo/NATO_Mi24_2.emat"); else mats.Insert("{6B80F9312588474C}Assets/DPF/FactionCamo/USSR_Mi24_2.emat");
    slots.Insert("ext3"); if(nato) mats.Insert("{C405E3C183D94C32}Assets/DPF/FactionCamo/NATO_Mi24_3.emat"); else mats.Insert("{8F2C0B4C2A3A4DE3}Assets/DPF/FactionCamo/USSR_Mi24_3.emat");
    slots.Insert("ext4"); if(nato) mats.Insert("{5F1BAF2074A84351}Assets/DPF/FactionCamo/NATO_Mi24_4.emat"); else mats.Insert("{99A1C726E80C414E}Assets/DPF/FactionCamo/USSR_Mi24_4.emat");
    slots.Insert("ext5"); if(nato) mats.Insert("{B6EA4FFF22EB4776}Assets/DPF/FactionCamo/NATO_Mi24_5.emat"); else mats.Insert("{1C7D4249FBE94550}Assets/DPF/FactionCamo/USSR_Mi24_5.emat");
    break;
   case "M923A1":
    slots.Insert("M923A1_Base"); if(nato) mats.Insert("{546911F65D254EF1}Assets/DPF/FactionCamo/NATO_M923A1_1.emat"); else mats.Insert("{1C3A87144F5C4483}Assets/DPF/FactionCamo/USSR_M923A1_1.emat");
    break;
   case "Ural4320":
    slots.Insert("Ural_Body"); if(nato) mats.Insert("{B955873426F9431B}Assets/DPF/FactionCamo/NATO_Ural4320_1.emat"); else mats.Insert("{E6FF3F1D10BD4F93}Assets/DPF/FactionCamo/USSR_Ural4320_1.emat");
    slots.Insert("Ural_Details"); if(nato) mats.Insert("{E9575CAAFC304796}Assets/DPF/FactionCamo/NATO_Ural4320_2.emat"); else mats.Insert("{D9B703049E0D426E}Assets/DPF/FactionCamo/USSR_Ural4320_2.emat");
    break;
   case "M998":
    slots.Insert("Assets/Vehicles/Wheeled/M998/Data/HMMWV_Body"); if(nato) mats.Insert("{AA3BB6315BD34CDE}Assets/DPF/FactionCamo/NATO_M998_1.emat"); else mats.Insert("{FFC8AC351500427D}Assets/DPF/FactionCamo/USSR_M998_1.emat");
    break;
   case "M151A2":
    slots.Insert("M151A2_Body"); if(nato) mats.Insert("{87B6F4371C42427D}Assets/DPF/FactionCamo/NATO_M151A2_1.emat"); else mats.Insert("{4E0D1B4EEEF9422B}Assets/DPF/FactionCamo/USSR_M151A2_1.emat");
    break;
   case "LAV25":
    slots.Insert("LAV25_body_exterior"); if(nato) mats.Insert("{42CDB4BE5DA449C1}Assets/DPF/FactionCamo/NATO_LAV25_1.emat"); else mats.Insert("{B98BC6BAD04E4CEA}Assets/DPF/FactionCamo/USSR_LAV25_1.emat");
    break;
   case "UAZ469":
    slots.Insert("UAZ469_Body"); if(nato) mats.Insert("{237AAF13674D4E79}Assets/DPF/FactionCamo/NATO_UAZ469_1.emat"); else mats.Insert("{CDB060D9B4E940B2}Assets/DPF/FactionCamo/USSR_UAZ469_1.emat");
    slots.Insert("UAZ469_Details"); if(nato) mats.Insert("{6313177768B746CE}Assets/DPF/FactionCamo/NATO_UAZ469_2.emat"); else mats.Insert("{F7DDDC1864F4482D}Assets/DPF/FactionCamo/USSR_UAZ469_2.emat");
    break;
   case "BRDM2":
    slots.Insert("BRDM2_body_exterior_1"); if(nato) mats.Insert("{05D7C954EA7F4E10}Assets/DPF/FactionCamo/NATO_BRDM2_1.emat"); else mats.Insert("{2E4F9F77A8754308}Assets/DPF/FactionCamo/USSR_BRDM2_1.emat");
    break;
   case "BTR70":
    slots.Insert("BTR_70_base_exterior_Body"); if(nato) mats.Insert("{3CD3FF8750974929}Assets/DPF/FactionCamo/NATO_BTR70_1.emat"); else mats.Insert("{DF27E0BFC020459D}Assets/DPF/FactionCamo/USSR_BTR70_1.emat");
    break;
   case "S105":
    slots.Insert("S105Body_mat"); if(nato) mats.Insert("{638361DEC0204418}Assets/DPF/FactionCamo/NATO_S105_1.emat"); else mats.Insert("{0FC5742D755E40EF}Assets/DPF/FactionCamo/USSR_S105_1.emat");
    break;
   case "S1203":
    slots.Insert("S1203_body"); if(nato) mats.Insert("{5BA3EF0AB89A489E}Assets/DPF/FactionCamo/NATO_S1203_1.emat"); else mats.Insert("{BCBB787F045D4F92}Assets/DPF/FactionCamo/USSR_S1203_1.emat");
    break;
   case "UAZ452":
    slots.Insert("uaz452_body"); if(nato) mats.Insert("{6AD311D95D72475E}Assets/DPF/FactionCamo/NATO_UAZ452_1.emat"); else mats.Insert("{146DBF5FB12740AA}Assets/DPF/FactionCamo/USSR_UAZ452_1.emat");
    break;
   case "UH1H":
    slots.Insert("UH_1H_Body01_6224CA051369DE45"); if(nato) mats.Insert("{BB31CE697F50495E}Assets/DPF/FactionCamo/NATO_UH1H_1.emat"); else mats.Insert("{20A17B0F5D2D4572}Assets/DPF/FactionCamo/USSR_UH1H_1.emat");
    break;
  }
 }
 static ResourceName Extra(string family,string slot,bool nato)
 {
  string lookup=ShortMaterial(slot); lookup.ToLower();
  array<ResourceName> found={};
  switch(family)
  {
   case "M151A2":
    switch(lookup)
    {
     case "m151a2_canvas":
     case "m151a2_canvas_merdc":
      if(nato) found.Insert("{4E8CAB2AFA0942EA}Assets/DPF/FactionCamo/NATO_FULL_M151A2_Canvas_MERDC_Winter.emat"); else found.Insert("{B92A3E2E450F45F2}Assets/DPF/FactionCamo/USSR_FULL_M151A2_Canvas_MERDC_Winter.emat");
      break;
    }
    break;
   case "M923A1":
    switch(lookup)
    {
     case "m923a1_cargo":
     case "m923a1_cargo_merdc":
      if(nato) found.Insert("{28BBDEAC82294DCB}Assets/DPF/FactionCamo/NATO_FULL_M923A1_Cargo_MERDC_Winter.emat"); else found.Insert("{140033375FB84309}Assets/DPF/FactionCamo/USSR_FULL_M923A1_Cargo_MERDC_Winter.emat");
      break;
     case "m923a1_com":
     case "m923a1_com_merdc":
      if(nato) found.Insert("{3ADF9C271EDF4281}Assets/DPF/FactionCamo/NATO_FULL_M923a1_COM_MERDC_Winter.emat"); else found.Insert("{D59A9A7F4B3E43C7}Assets/DPF/FactionCamo/USSR_FULL_M923a1_COM_MERDC_Winter.emat");
      break;
     case "m923a1_cargo_int":
     case "m923a1_cargo_merdc_int":
      if(nato) found.Insert("{49463ABC696F4B8F}Assets/DPF/FactionCamo/NATO_FULL_M923A1_Cargo_MERDC_int_Winter.emat"); else found.Insert("{F27903F3A28740ED}Assets/DPF/FactionCamo/USSR_FULL_M923A1_Cargo_MERDC_int_Winter.emat");
      break;
     case "m944a1_repair_truck_body":
     case "m944a1_repair_truck_body_merdc":
      if(nato) found.Insert("{618A17AFF3FE4B6E}Assets/DPF/FactionCamo/NATO_FULL_M944A1_Repair_Truck_Body_MERDC_Winter.emat"); else found.Insert("{8E95B49ECF384BA7}Assets/DPF/FactionCamo/USSR_FULL_M944A1_Repair_Truck_Body_MERDC_Winter.emat");
      break;
     case "m923a1_canvas":
     case "m923a1_cargo_canvas":
     case "m923a1_cargo_canvas_merdc":
      if(nato) found.Insert("{DA9A0C91163C419A}Assets/DPF/FactionCamo/NATO_FULL_M923A1_Cargo_canvas_MERDC_Winter.emat"); else found.Insert("{B941189965CD406E}Assets/DPF/FactionCamo/USSR_FULL_M923A1_Cargo_canvas_MERDC_Winter.emat");
      break;
     case "m923a1_fuel_tank":
     case "m923a1_fuel_tank_merdc":
      if(nato) found.Insert("{EEA00F117EDD4DE3}Assets/DPF/FactionCamo/NATO_FULL_M923A1_Fuel_tank_MERDC_Winter.emat"); else found.Insert("{737DC1381509411E}Assets/DPF/FactionCamo/USSR_FULL_M923A1_Fuel_tank_MERDC_Winter.emat");
      break;
    }
    break;
   case "M998":
    switch(lookup)
    {
     case "m997_ambulance_exterior":
     case "m997_ambulance_exterior_merdc":
      if(nato) found.Insert("{952A10EF89BF4413}Assets/DPF/FactionCamo/NATO_FULL_M997_Ambulance_Exterior_MERDC_Winter.emat"); else found.Insert("{78FB0CC752AA42FE}Assets/DPF/FactionCamo/USSR_FULL_M997_Ambulance_Exterior_MERDC_Winter.emat");
      break;
     case "hmmwv_body_merdc_roof":
     case "hmmwv_body_roof":
      if(nato) found.Insert("{C89C14DBC99B4AE6}Assets/DPF/FactionCamo/NATO_FULL_HMMWV_Body_Merdc_Roof_Winter.emat"); else found.Insert("{6CEFBC4C59F84392}Assets/DPF/FactionCamo/USSR_FULL_HMMWV_Body_Merdc_Roof_Winter.emat");
      break;
     case "hmmwv_body_cloth":
     case "hmmwv_body_merdc_cloth":
      if(nato) found.Insert("{E1028ADE7A8548A9}Assets/DPF/FactionCamo/NATO_FULL_HMMWV_Body_Merdc_Cloth_Winter.emat"); else found.Insert("{CFF7CA4FDD604EAF}Assets/DPF/FactionCamo/USSR_FULL_HMMWV_Body_Merdc_Cloth_Winter.emat");
      break;
    }
    break;
   case "Mi8MT":
    switch(lookup)
    {
     case "exterier_35715eb3956d22b9":
     case "mi8_body":
      if(nato) found.Insert("{C7307BE68D6E4D8B}Assets/DPF/FactionCamo/NATO_FULL_Mi8_Body_Winter.emat"); else found.Insert("{B1B346DE703A482E}Assets/DPF/FactionCamo/USSR_FULL_Mi8_Body_Winter.emat");
      break;
    }
    break;
   case "Ural4320":
    switch(lookup)
    {
     case "ural_4320_canvas":
     case "ural_4320_canvas_fia":
     case "ural_canvas":
      if(nato) found.Insert("{10D840F38CBF457F}Assets/DPF/FactionCamo/NATO_FULL_Ural_4320_Canvas_FIA_Winter.emat"); else found.Insert("{6A7D9DEA25454ACF}Assets/DPF/FactionCamo/USSR_FULL_Ural_4320_Canvas_FIA_Winter.emat");
      break;
     case "ural_4320_cargo":
     case "ural_4320_cargo_fia":
     case "ural_cargo":
      if(nato) found.Insert("{3BDFC694E03A45AD}Assets/DPF/FactionCamo/NATO_FULL_Ural_4320_Cargo_FIA_Winter.emat"); else found.Insert("{264B74A192B24276}Assets/DPF/FactionCamo/USSR_FULL_Ural_4320_Cargo_FIA_Winter.emat");
      break;
     case "ural_4320_cistern":
     case "ural_4320_cistern_fia":
     case "ural_cistern":
      if(nato) found.Insert("{6D640F72D4734893}Assets/DPF/FactionCamo/NATO_FULL_Ural_4320_Cistern_FIA_Winter.emat"); else found.Insert("{5FF6139BC6B24140}Assets/DPF/FactionCamo/USSR_FULL_Ural_4320_Cistern_FIA_Winter.emat");
      break;
     case "ural_4320_repair":
     case "ural_4320_repair_fia":
     case "ural_repair":
      if(nato) found.Insert("{B49054506E5F4BE3}Assets/DPF/FactionCamo/NATO_FULL_Ural_4320_Repair_FIA_Winter.emat"); else found.Insert("{3894E0D4F6234543}Assets/DPF/FactionCamo/USSR_FULL_Ural_4320_Repair_FIA_Winter.emat");
      break;
     case "ural_4320_com":
     case "ural_4320_com_exterior":
     case "ural_4320_com_fia":
      if(nato) found.Insert("{DA9574C1838F420D}Assets/DPF/FactionCamo/NATO_FULL_Ural_4320_Com_FIA_Winter.emat"); else found.Insert("{5A05B97FC6E94ADC}Assets/DPF/FactionCamo/USSR_FULL_Ural_4320_Com_FIA_Winter.emat");
      break;
    }
    break;
  }
  if(!found.IsEmpty()) return found[0];
  return "";
 }
 static string ShortMaterial(string value)
 {
  array<string> pathParts={}; value.Split("/",pathParts,true);
  if(!pathParts.IsEmpty())value=pathParts[pathParts.Count()-1];
  value.Replace(".emat","");
  return value;
 }
 // Cosmetic-exclusive aliases for known exterior materials across color variants.
 static ResourceName ExteriorAlias(string family,string slot,bool nato,array<string> rootSlots,array<ResourceName> rootMats)
 {
  string key=ShortMaterial(slot); key.ToLower();
  if(key.Contains("interior") || key.Contains("_int") || key.Contains("glass") || key.Contains("decal") || key.Contains("wheel") || key.Contains("light") || key.Contains("window") || key.Contains("wire") || key.Contains("unique") || key.Contains("text"))return "";
  if(family=="M998")
  {
   if(key.Contains("hmmwv_body") && key.Contains("roof"))return Extra(family,"HMMWV_Body_Roof",nato);
   if(key.Contains("hmmwv_body") && key.Contains("cloth"))return Extra(family,"HMMWV_Body_Cloth",nato);
   if(key.Contains("m997_ambulance_exterior"))return Extra(family,"M997_Ambulance_Exterior",nato);
   if(key.Contains("hmmwv_body"))return rootMats[0];
  }
  if(family=="M923A1")
  {
   if(key.Contains("m923a1_cargo") && key.Contains("canvas"))return Extra(family,"M923A1_Cargo_canvas",nato);
   if(key.Contains("m923a1_canvas"))return Extra(family,"M923A1_Canvas",nato);
   if(key.Contains("m923a1_cargo"))return Extra(family,"M923A1_Cargo",nato);
   if(key.Contains("m923a1_com"))return Extra(family,"M923a1_COM",nato);
   if(key.Contains("m923a1_fuel_tank"))return Extra(family,"M923A1_Fuel_tank",nato);
   if(key.Contains("m944a1_repair_truck_body"))return Extra(family,"M944A1_Repair_Truck_Body",nato);
  }
  if(family=="M151A2" && key.Contains("m151a2_canvas"))return Extra(family,"M151A2_Canvas",nato);
  if(family=="Ural4320")
  {
   if(key.Contains("ural_4320_canvas") || key.Contains("ural_canvas"))return Extra(family,"Ural_4320_Canvas",nato);
   if(key.Contains("ural_4320_cargo") || key.Contains("ural_cargo"))return Extra(family,"Ural_4320_Cargo",nato);
   if(key.Contains("ural_4320_cistern") || key.Contains("ural_cistern"))return Extra(family,"Ural_4320_Cistern",nato);
   if(key.Contains("ural_4320_repair") || key.Contains("ural_repair"))return Extra(family,"Ural_4320_Repair",nato);
   if(key.Contains("ural_4320_com") || key.Contains("ural_com"))return Extra(family,"Ural_4320_Com",nato);
   if(key.Contains("ural_4320_body") || key.Contains("ural_body"))return rootMats[0];
   if(key.Contains("ural_4320_details") || key.Contains("ural_details"))return rootMats[1];
  }
  if(family=="UAZ469")
  {
   if(key.Contains("uaz469_body"))return rootMats[0];
   if(key.Contains("uaz469_details"))return rootMats[1];
  }
  if(family=="UAZ452" && key.Contains("uaz452_body"))return rootMats[0];
  if(family=="S105" && key.Contains("s105body_mat"))return rootMats[0];
  if(family=="S1203" && key.Contains("s1203_body"))return rootMats[0];
  if(family=="BRDM2" && key.Contains("brdm2_body_exterior_1"))return rootMats[0];
  if(family=="BTR70" && key.Contains("btr_70_base_exterior_body"))return rootMats[0];
  if(family=="Mi8MT" && (key.Contains("exterier_35715eb3956d22b9") || key.Contains("mi8_body")))return rootMats[0];
  for(int j=0;j<rootSlots.Count();j++)
  {
   string known=ShortMaterial(rootSlots[j]); known.ToLower();
   if(key==known)return rootMats[j];
  }
  if(family=="UH1H" && key.Contains("uh_1h_body01"))return rootMats[0];
  return "";
 }
 static ResourceName ResolvedMat(string family,string slot,bool nato,array<string> rootSlots,array<ResourceName> rootMats)
 {
  ResourceName mat=Extra(family,slot,nato);
  if(mat!="")return mat;
  mat=ExteriorAlias(family,slot,nato,rootSlots,rootMats); if(mat!="")return mat;
  string shortSlot=ShortMaterial(slot);
  mat=Extra(family,shortSlot,nato);
  if(mat!="")return mat;
  for(int j=0;j<rootSlots.Count();j++)
  {
   if(slot==rootSlots[j] || shortSlot==ShortMaterial(rootSlots[j]))return rootMats[j];
  }
  return "";
 }
 static ResourceName PartMaterial(string family,string slot,string path,string current,bool nato,array<string> rootSlots,array<ResourceName> rootMats)
 {
  if(family=="Ural4320" && slot=="base1")
  {
   string partPath=path; partPath.ToLower();
   if(current.Contains("Ural_4320_Cargo_FIA.emat") || current.Contains("Ural_4320_Cargo_FIA_Winter.emat") || partPath.Contains("_cargo"))
     return Extra(family,"Ural_4320_Cargo",nato);
   if(partPath.Contains("_canvas"))return Extra(family,"Ural_4320_Canvas",nato);
   if(partPath.Contains("_fuel_tank"))return Extra(family,"Ural_4320_Cistern",nato);
   if(partPath.Contains("_repair_box"))return Extra(family,"Ural_4320_Repair",nato);
   if(partPath.Contains("_combox"))return Extra(family,"Ural_4320_Com",nato);
  }
  return ResolvedMat(family,slot,nato,rootSlots,rootMats);
 }
 static bool ApplyPartMesh(IEntity owner,string family,bool nato,array<string> rootSlots,array<ResourceName> rootMats)
 {
  if(!owner || !owner.GetPrefabData() || !owner.GetVObject())return false;
  string path=owner.GetPrefabData().GetPrefabName();
  ResourceName model; string current;
  if(!SCR_Global.GetModelAndRemapFromResource(path,model,current))return false;
  if(model!=owner.GetVObject().GetResourceName())return false;
  Resource mesh=Resource.Load(model);
  if(!mesh || !mesh.IsValid())return false;
  VObject visual=mesh.GetResource().ToVObject();
  if(!visual)return false;
  string meshMaterials[128];
  int count=visual.GetMaterials(meshMaterials);
  array<string> parts={}; current.Split(";",parts,true);
  array<string> done={};
  string next="";
  int changed=0;
  foreach(string part:parts)
  {
   array<string> fields={}; part.Split("'",fields,true);
   if(fields.Count()>=2 && part.Contains("$remap "))
   {
    string slot=fields[1];
    ResourceName replacement=PartMaterial(family,slot,path,current,nato,rootSlots,rootMats);
    if(replacement=="")
    {
     foreach(string field:fields)
     {
      replacement=ResolvedMat(family,field,nato,rootSlots,rootMats);
      if(replacement!="")break;
     }
    }
    if(replacement!="")
    {
     Resource mat=Resource.Load(replacement);
     if(mat && mat.IsValid())
     {
      next+="$remap '"+slot+"' '"+replacement+"';";
      done.Insert(slot);
      changed++;
      continue;
     }
    }
   }
   if(!part.IsEmpty())next+=part+";";
  }
  for(int i=0;i<count && i<128;i++)
  {
   string slotName=meshMaterials[i];
   ResourceName replacement=PartMaterial(family,slotName,path,current,nato,rootSlots,rootMats);
   if(replacement=="")continue;
   if(done.Contains(slotName))continue;
   Resource mat=Resource.Load(replacement);
   if(!mat || !mat.IsValid())continue;
   next+="$remap '"+slotName+"' '"+replacement+"';";
   changed++;
  }
  if(changed>0)
  {
   owner.SetObject(visual,next);
   Print(string.Format("DPF_FULL_LIVERY %1 %2 %3",family,changed,path));
   return true;
  }
  else
  {
   string modelLower=model; modelLower.ToLower();
   string familyLower=family; familyLower.ToLower();
   if(modelLower.Contains(familyLower))
   {
    string all="";
    for(int k=0;k<count && k<128;k++)all+=meshMaterials[k]+"|";
    Print("DPF_FULL_VISUAL "+path+" "+all+" remap="+current);
   }
  }
  return false;
 }
 static void PaintChildren(IEntity parent,string family,bool nato,array<string> slots,array<ResourceName> mats,int depth=0)
 {
  if(!parent || depth>8)return;
  IEntity child=parent.GetChildren();
  while(child)
  {
   IEntity nextChild=child.GetSibling();
   if(!Vehicle.Cast(child))
   {
    ApplyPartMesh(child,family,nato,slots,mats);
    PaintChildren(child,family,nato,slots,mats,depth+1);
   }
   child=nextChild;
  }
 }
 static bool Apply(IEntity owner,string family)
 {
  if(!owner || !owner.GetPrefabData() || !owner.GetVObject())return false;
  int side=Side(owner,family); if(side==0)return false;
  array<string> slots={}; array<ResourceName> mats={}; Map(family,side==1,slots,mats);
  if(family=="Mi8MT")
  {
   slots.Insert("Exterier_35715EB3956D22B9");
   if(side==1) mats.Insert("{C7307BE68D6E4D8B}Assets/DPF/FactionCamo/NATO_FULL_Mi8_Body_Winter.emat");
   else mats.Insert("{B1B346DE703A482E}Assets/DPF/FactionCamo/USSR_FULL_Mi8_Body_Winter.emat");
  }
  if(slots.IsEmpty())return false;
  if(ApplyPartMesh(owner,family,side==1,slots,mats))
  {
   PaintChildren(owner,family,side==1,slots,mats);
   Print(string.Format("DPF_LIVERY_APPLIED %1 %2 %3",side,family,owner.GetPrefabData().GetPrefabName()));
   return true;
  }
  string path=owner.GetPrefabData().GetPrefabName();
  ResourceName model; string current;
  if(!SCR_Global.GetModelAndRemapFromResource(path,model,current))return false;
  if(model!=owner.GetVObject().GetResourceName())return false;
  array<string> parts={};current.Split(";",parts,true);
  string next="";
  foreach(string part:parts)
  {
   bool replace=false;
   foreach(string slot:slots) { if(part.Contains("$remap '"+slot+"'"))replace=true; }
   if(!replace && !part.IsEmpty()) next+=part+";";
  }
  for(int i=0;i<slots.Count();i++)
  {
   Resource mat=Resource.Load(mats[i]);
   if(!mat || !mat.IsValid()){Print("DPF_LIVERY_INVALID "+mats[i]);return false;}
   next+="$remap '"+slots[i]+"' '"+mats[i]+"';";
  }
  Resource mesh=Resource.Load(model);
  if(!mesh || !mesh.IsValid())return false;
  VObject visual=mesh.GetResource().ToVObject();
  if(!visual)return false;
  owner.SetObject(visual,next);
  PaintChildren(owner,family,side==1,slots,mats);
  Print(string.Format("DPF_LIVERY_APPLIED %1 %2 %3",side,family,path));
  return true;
 }
}
modded class SCR_EditableVehicleComponent
{
 protected bool m_DPF_LiveryApplied;
 override void OnPostInit(IEntity owner)
 {
  super.OnPostInit(owner);
  if(System.IsConsoleApp() || !GetGame() || !GetGame().GetCallqueue())return;
#ifdef WORKBENCH
  if(!GetGame().InPlayMode())return;
#endif
  GetGame().GetCallqueue().CallLater(DPF_ApplyLivery,300,false);
  GetGame().GetCallqueue().CallLater(DPF_ApplyLivery,2000,false);
 }
 protected void DPF_ApplyLivery()
 {
  if(m_DPF_LiveryApplied || !DPF_AVRules.Active())return;
  IEntity owner=GetOwner();
  string family=DPF_NoelGarlands.Family(owner);
  if(family.IsEmpty())return;
  m_DPF_LiveryApplied=DPF_CatalogSnowPaint.Apply(owner,family);
 }
 override void OnDelete(IEntity owner)
 {
  if(GetGame() && GetGame().GetCallqueue())GetGame().GetCallqueue().Remove(DPF_ApplyLivery);
  super.OnDelete(owner);
 }
}