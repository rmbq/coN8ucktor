// Create functions at listed entries and apply names from a TSV (addr<TAB>name[<TAB>comment]).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.cmd.disassemble.ArmDisassembleCommand;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class ApplyFixups extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        int made = 0, named = 0;
        if (a.length > 0 && new File(a[0]).exists()) {
            for (String l : Files.readAllLines(Paths.get(a[0]))) {
                l = l.trim(); if (l.isEmpty()) continue;
                Address ad = toAddr(Long.parseLong(l, 16));
                if (getFunctionAt(ad) != null) continue;
                if (getInstructionAt(ad) == null) new ArmDisassembleCommand(ad, null, true).applyTo(currentProgram, monitor);
                Function f = getFunctionContaining(ad);
                if (f != null && !f.getEntryPoint().equals(ad)) {
                    // split: shrink the existing function is hard; just create a new one
                }
                if (new CreateFunctionCmd(ad).applyTo(currentProgram, monitor)) made++;
            }
        }
        if (a.length > 1 && new File(a[1]).exists()) {
            for (String l : Files.readAllLines(Paths.get(a[1]))) {
                if (l.startsWith("#") || l.isBlank()) continue;
                String[] p = l.split("\t");
                Address ad = toAddr(Long.parseLong(p[0].replace("0x",""), 16));
                Function f = getFunctionAt(ad);
                if (f == null) { new ArmDisassembleCommand(ad, null, true).applyTo(currentProgram, monitor); new CreateFunctionCmd(ad).applyTo(currentProgram, monitor); f = getFunctionAt(ad); }
                try {
                    if (f != null) f.setName(p[1], SourceType.USER_DEFINED);
                    else createLabel(ad, p[1], true);
                    if (p.length > 2 && f != null) f.setComment(p[2]);
                    named++;
                } catch (Exception e) { println("name fail " + l + ": " + e.getMessage()); }
            }
        }
        analyzeChanges(currentProgram);
        println("Fixups: created " + made + ", named " + named);
    }
}
