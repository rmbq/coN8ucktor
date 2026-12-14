// Prepare a raw Cortex-M image: RAM/peripheral blocks, vector-table entry functions.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.listing.*;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.cmd.disassemble.ArmDisassembleCommand;
import java.util.*;

public class PrepCortexM extends GhidraScript {
    String[] SYS = {"InitialSP","Reset_Handler","NMI_Handler","HardFault_Handler","MemManage_Handler","BusFault_Handler","UsageFault_Handler","Reserved7","Reserved8","Reserved9","Reserved10","SVC_Handler","DebugMon_Handler","Reserved13","PendSV_Handler","SysTick_Handler"};
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        long[][] blocks = {{0x20000000L,0x10000L},{0x40000000L,0x30000L},{0x48000000L,0x2000L},{0xE0000000L,0x100000L},{0x1FFFF000L,0x1000L}};
        String[] names = {"RAM","PERIPH","AHB2_GPIO","PPB","SYSMEM"};
        // Optional script args after the vector count: NAME:BASE:SIZE (hex) replace the default map.
        String[] sa = getScriptArgs();
        if (sa.length > 1) {
            blocks = new long[sa.length - 1][2];
            names = new String[sa.length - 1];
            for (int k = 1; k < sa.length; k++) {
                String[] f = sa[k].split(":");
                names[k - 1] = f[0];
                blocks[k - 1][0] = Long.parseLong(f[1].replace("0x", ""), 16);
                blocks[k - 1][1] = Long.parseLong(f[2].replace("0x", ""), 16);
            }
        }
        for (int i=0;i<blocks.length;i++) {
            Address a = sp.getAddress(blocks[i][0]);
            if (mem.getBlock(a)!=null) continue;
            MemoryBlock b = mem.createUninitializedBlock(names[i], a, blocks[i][1], false);
            b.setRead(true); b.setWrite(true); b.setExecute(false);
            if (!names[i].startsWith("RAM") && !names[i].startsWith("SRAM")) b.setVolatile(true);
        }
        Address base = currentProgram.getMinAddress();
        int n = (getScriptArgs().length>0?Integer.parseInt(getScriptArgs()[0]):64);
        SymbolTable st = currentProgram.getSymbolTable();
        st.createLabel(base, "__Vectors", SourceType.USER_DEFINED);
        Set<Long> done = new HashSet<>();
        for (int i=0;i<n;i++) {
            Address slot = base.add(i*4);
            long v = mem.getInt(slot) & 0xffffffffL;
            createDWord(slot);
            if (i==0 || (v&1)==0 || v==0) continue;
            Address t = sp.getAddress(v & ~1L);
            if (!mem.contains(t)) continue;
            String nm = i<16 ? SYS[i] : String.format("IRQ%d_Handler", i-16);
            if (done.add(v)) {
                try { st.createLabel(t, nm, SourceType.USER_DEFINED); } catch (Exception e) {}
                new ArmDisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
                new CreateFunctionCmd(t).applyTo(currentProgram, monitor);
            } else {
                st.createLabel(t, nm, SourceType.USER_DEFINED);
            }
        }
        setAnalysisOption(currentProgram, "ARM Aggressive Instruction Finder", "true");
        println("Prep done");
    }
}
