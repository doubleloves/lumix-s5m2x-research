const res = await eda.pcb_Drc.check(true, false, true);
return {count: Array.isArray(res) ? res.length : null, violations: res};
