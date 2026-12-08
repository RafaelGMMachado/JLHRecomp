import java.io.File;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.util.Map;
import java.util.TreeMap;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.mem.MemoryBlock;

public class ExportAnalysisSummary extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 1) {
            throw new IllegalArgumentException("Usage: ExportAnalysisSummary.java <output-path>");
        }
        File output = new File(args[0]).getAbsoluteFile();
        File parent = output.getParentFile();
        if (parent != null && !parent.isDirectory() && !parent.mkdirs()) {
            throw new IllegalStateException("Could not create output directory: " + parent);
        }

        int functionCount = 0;
        int autoNamedCount = 0;
        int otherNamedCount = 0;
        Map<String, Integer> functionsByBlock = new TreeMap<>();
        StringBuilder samples = new StringBuilder();
        StringBuilder otherNames = new StringBuilder();
        FunctionIterator functions = currentProgram.getFunctionManager().getFunctions(true);
        while (functions.hasNext()) {
            Function function = functions.next();
            functionCount++;
            String name = function.getName();
            Address entry = function.getEntryPoint();
            if (name.startsWith("FUN_")) {
                autoNamedCount++;
                if (samples.length() < 1800) {
                    samples.append(String.format("%s %s%n", entry, name));
                }
            } else {
                otherNamedCount++;
                otherNames.append(String.format("%s %s%n", entry, name));
            }
            MemoryBlock block = currentProgram.getMemory().getBlock(entry);
            String blockName = block == null ? "<unmapped>" : block.getName();
            functionsByBlock.put(blockName, functionsByBlock.getOrDefault(blockName, 0) + 1);
        }

        try (PrintWriter writer = new PrintWriter(output, StandardCharsets.UTF_8)) {
            writer.println("PROGRAM=" + currentProgram.getName());
            writer.println("LANGUAGE=" + currentProgram.getLanguageID().getIdAsString());
            writer.println("FUNCTIONS_TOTAL=" + functionCount);
            writer.println("FUNCTIONS_AUTO_NAMED=" + autoNamedCount);
            writer.println("FUNCTIONS_OTHER_NAMES=" + otherNamedCount);
            writer.println("FUNCTIONS_BY_MEMORY_BLOCK=");
            for (Map.Entry<String, Integer> entry : functionsByBlock.entrySet()) {
                writer.println("  " + entry.getKey() + ": " + entry.getValue());
            }
            writer.println("MEMORY_BLOCKS=");
            for (MemoryBlock block : currentProgram.getMemory().getBlocks()) {
                writer.printf("  %s %s..%s size=%d initialized=%s R=%s W=%s X=%s%n",
                    block.getName(), block.getStart(), block.getEnd(), block.getSize(),
                    block.isInitialized(), block.isRead(), block.isWrite(), block.isExecute());
            }
            writer.println("OTHER_FUNCTION_NAMES=");
            writer.print(otherNames.toString());
            writer.println("SAMPLE_AUTO_NAMED_FUNCTIONS=");
            writer.print(samples.toString());
        }
        println("Wrote Ghidra analysis summary: " + output);
    }
}
