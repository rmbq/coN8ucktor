// Dump decompiled C for all functions, plus function index and string xrefs.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;

public class DumpAll extends GhidraScript {
    public void run() throws Exception {
        String out = getScriptArgs()[0];
        new File(out).mkdirs();
        DecompInterface d = new DecompInterface();
        DecompileOptions o = new DecompileOptions();
        d.setOptions(o); d.toggleCCode(true); d.toggleSyntaxTree(false);
        d.openProgram(currentProgram);
        PrintWriter all = new PrintWriter(new FileWriter(out+"/all.c"));
        PrintWriter idx = new PrintWriter(new FileWriter(out+"/functions.tsv"));
        idx.println("entry\tname\tsize\tcallers\tcallees");
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        int cnt=0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            StringBuilder cr = new StringBuilder(), ce = new StringBuilder();
            for (Function c : f.getCallingFunctions(monitor)) cr.append(c.getEntryPoint()).append(',');
            for (Function c : f.getCalledFunctions(monitor)) ce.append(c.getEntryPoint()).append(',');
            idx.println(f.getEntryPoint()+"\t"+f.getName()+"\t"+f.getBody().getNumAddresses()+"\t"+cr+"\t"+ce);
            DecompileResults r = d.decompileFunction(f, 60, monitor);
            all.println("// ===== " + f.getEntryPoint() + " " + f.getName());
            if (r != null && r.decompileCompleted()) all.println(r.getDecompiledFunction().getC());
            else all.println("// decompile failed: " + (r==null?"null":r.getErrorMessage()));
            cnt++;
        }
        all.close(); idx.close();
        PrintWriter sw = new PrintWriter(new FileWriter(out+"/strings.tsv"));
        for (Data dt : currentProgram.getListing().getDefinedData(true)) {
            if (!dt.hasStringValue()) continue;
            StringBuilder refs = new StringBuilder();
            for (Reference r : getReferencesTo(dt.getAddress())) {
                Function f = getFunctionContaining(r.getFromAddress());
                refs.append(r.getFromAddress()).append('@').append(f==null?"?":f.getName()).append(',');
            }
            String v = String.valueOf(dt.getValue()).replace("\n","\\n").replace("\t","\\t");
            sw.println(dt.getAddress()+"\t"+v+"\t"+refs);
        }
        sw.close();
        println("Dumped " + cnt + " functions to " + out);
    }
}
