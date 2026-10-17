import ghidra.app.decompiler.flatapi.FlatDecompilerAPI;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import java.io.File;
import java.io.PrintWriter;

public class DecompileAll extends GhidraScript {
    @Override
    public void run() throws Exception {
        FlatDecompilerAPI api = new FlatDecompilerAPI(this);
        api.initialize();
        FunctionIterator iter = currentProgram.getFunctionManager().getFunctions(true);
        File out = new File("/home/berke/Work/azureblade-driver-reverse-engineering/decomp/all_decompiled.c");
        PrintWriter pw = new PrintWriter(out);
        while (iter.hasNext()) {
            Function f = iter.next();
            pw.println("// =============================================================================");
            pw.println("// Function: " + f.getName() + " @ " + f.getEntryPoint());
            pw.println("// =============================================================================");
            try {
                String c = api.decompile(f);
                pw.println(c);
            } catch (Exception e) {
                pw.println("// Decompilation failed: " + e.getMessage());
            }
            pw.println();
        }
        pw.close();
        api.dispose();
    }
}
