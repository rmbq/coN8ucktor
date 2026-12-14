// Dump every call site of selected functions with constant-propagated
// argument registers (r0-r3) and the instructions leading up to the call.
// Args: <output file> <function name> [<function name> ...]
// A trailing '*' in a name matches by prefix.
//@category Analysis
import ghidra.app.script.GhidraScript;
import ghidra.app.plugin.core.analysis.ConstantPropagationContextEvaluator;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.util.SymbolicPropogator;
import java.io.PrintWriter;
import java.util.*;

public class DumpCallSites extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] a = getScriptArgs();
        PrintWriter out = new PrintWriter(a[0], "UTF-8");
        FunctionManager fm = currentProgram.getFunctionManager();
        Listing listing = currentProgram.getListing();
        Map<Function, SymbolicPropogator> cache = new HashMap<>();
        String[] regs = {"r0", "r1", "r2", "r3"};
        for (int i = 1; i < a.length; i++) {
            String want = a[i];
            boolean prefix = want.endsWith("*");
            String stem = prefix ? want.substring(0, want.length() - 1) : want;
            for (Function target : fm.getFunctions(true)) {
                String tn = target.getName();
                if (prefix ? !tn.startsWith(stem) : !tn.equals(stem)) continue;
                for (Reference r : getReferencesTo(target.getEntryPoint())) {
                    if (!r.getReferenceType().isCall()) continue;
                    Address call = r.getFromAddress();
                    Function caller = fm.getFunctionContaining(call);
                    out.printf("=== %s <- %s @ %s%n", tn, caller == null ? "?" : caller.getName(), call);
                    if (caller != null) {
                        SymbolicPropogator p = cache.get(caller);
                        if (p == null) {
                            p = new SymbolicPropogator(currentProgram);
                            p.flowConstants(caller.getEntryPoint(), caller.getBody(),
                                new ConstantPropagationContextEvaluator(monitor, true), false, monitor);
                            cache.put(caller, p);
                        }
                        StringBuilder sb = new StringBuilder("args:");
                        for (String rn : regs) {
                            Register reg = currentProgram.getRegister(rn);
                            SymbolicPropogator.Value v = p.getRegisterValue(call, reg);
                            if (v == null) sb.append(" ").append(rn).append("=?");
                            else if (v.isRegisterRelativeValue())
                                sb.append(" ").append(rn).append("=").append(v.getRelativeRegister().getName())
                                  .append(String.format("%+d", v.getValue()));
                            else sb.append(" ").append(rn).append(String.format("=0x%x", v.getValue()));
                        }
                        out.println(sb);
                    }
                    Instruction ins = listing.getInstructionAt(call);
                    List<String> prev = new ArrayList<>();
                    Instruction p = ins;
                    for (int k = 0; k < 24 && p != null; k++) {
                        p = p.getPrevious();
                        if (p == null) break;
                        prev.add(0, String.format("  %s  %s", p.getAddress(), p));
                    }
                    for (String s : prev) out.println(s);
                    out.printf("  %s  %s%n", call, ins);
                }
            }
        }
        out.close();
        println("call sites written to " + a[0]);
    }
}
