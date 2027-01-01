// Re-apply the v3 DRC rule set after a rebuild.
// - via: 0.2 mm drill / 0.4 mm pad minimum (JLC 4-layer high precision option)
// - track <-> TH pad and track <-> via clearance: 5 mil (0.127 mm)
// - track-track stays at the tool default (0.102 mm); our layout actually uses >= 6.0 mil
// - Slot Region row/col stays at the stock defaults (the phantom slot region was removed from the footprint,
//   see v3_fix_slot_region.py -- do NOT zero the slot rules)
// Usage: eda.js run --dir nand_reader_v3 --file v3_apply_rules.js --pcb
const cur = await eda.pcb_Drc.getCurrentRuleConfiguration();
const cfg = cur.config;
const vs = cfg.Physics['Via Size'].viaSize.form;
vs.viaOuterdiameterMin = 0.4; vs.viaInnerdiameterMin = 0.2;
vs.viaOuterdiameterDefault = 0.5; vs.viaInnerdiameterDefault = 0.3;
const sp = cfg.Spacing['Safe Spacing'];
for (const k of ['copperThickness1oz', 'copperThickness2oz']) {
  if (!sp[k] || !sp[k].tables || !sp[k].tables['1']) continue;
  const tbl = sp[k].tables['1'].content;
  for (const r of [2, 5]) for (let c = 0; c < tbl[r].length; c++) tbl[r][c] = 0.127;
  tbl[0][0] = Math.min(tbl[0][0], 0.127);
}
// v5c: unify the SMD-pad rows to the design contract clearance (0.127 mm = 5 mil)
// -- the layout was placed/routed against pcb.rules.clearance = 5 mil.
for (const k of ['copperThickness1oz', 'copperThickness2oz']) {
  const t = cfg.Spacing['Safe Spacing'][k]?.tables?.['1']?.content;
  if (!t) continue;
  for (let c = 0; c < t[1].length; c++) t[1][c] = 0.127;
}
const ok = await eda.pcb_Drc.overwriteCurrentRuleConfiguration(cfg);
let saved = null;
try { saved = await eda.pcb_Document.save(); } catch (e) { saved = String(e); }
return {ok, saved: String(saved).slice(0, 80), name: await eda.pcb_Drc.getCurrentRuleConfigurationName()};
