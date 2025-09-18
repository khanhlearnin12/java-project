import javax.swing.*;
import java.awt.*;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Paths;

public class SearchGUI extends JFrame {

    private JTextArea resultArea;
    private JTextArea cCodeArea;
    private JTextArea javaCodeArea;

    public SearchGUI() {
        setTitle("搜尋演算法時間評估報告");
        setSize(1000, 800);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        
        setLayout(new BorderLayout(10, 10));

        // GUI 組件
        JPanel topPanel = new JPanel();
        topPanel.setLayout(new FlowLayout());
        JButton runButton = new JButton("執行搜尋與產生報告");
        topPanel.add(runButton);
        add(topPanel, BorderLayout.NORTH);

        // 結果顯示區
        resultArea = new JTextArea(10, 50);
        resultArea.setFont(new Font("Monospaced", Font.PLAIN, 14));
        resultArea.setEditable(false);
        JScrollPane resultScrollPane = new JScrollPane(resultArea);
        add(resultScrollPane, BorderLayout.CENTER);

        // 程式碼顯示區
        JSplitPane codeSplitPane = new JSplitPane(JSplitPane.HORIZONTAL_SPLIT);
        codeSplitPane.setResizeWeight(0.5);

        cCodeArea = new JTextArea();
        cCodeArea.setFont(new Font("Monospaced", Font.PLAIN, 12));
        cCodeArea.setEditable(false);
        JScrollPane cCodeScrollPane = new JScrollPane(cCodeArea);
        cCodeScrollPane.setBorder(BorderFactory.createTitledBorder("C 程式碼 (search_algorithms.c)"));
        
        javaCodeArea = new JTextArea();
        javaCodeArea.setFont(new Font("Monospaced", Font.PLAIN, 12));
        javaCodeArea.setEditable(false);
        JScrollPane javaCodeScrollPane = new JScrollPane(javaCodeArea);
        javaCodeScrollPane.setBorder(BorderFactory.createTitledBorder("Java GUI 程式碼 (SearchGUI.java)"));

        codeSplitPane.setLeftComponent(cCodeScrollPane);
        codeSplitPane.setRightComponent(javaCodeScrollPane);
        add(codeSplitPane, BorderLayout.SOUTH);
        
        // 載入程式碼
        loadCode();

        // 執行按鈕的事件處理
        runButton.addActionListener(e -> {
            runSearchProgram();
        });
    }

    private void loadCode() {
        try {
            String cCode = new String(Files.readAllBytes(Paths.get("search_algorithms.c")));
            cCodeArea.setText(cCode);
            String javaCode = new String(Files.readAllBytes(Paths.get("SearchGUI.java")));
            javaCodeArea.setText(javaCode);
        } catch (IOException ex) {
            JOptionPane.showMessageDialog(this, "無法讀取程式碼檔案: " + ex.getMessage(), "錯誤", JOptionPane.ERROR_MESSAGE);
        }
    }

    private void runSearchProgram() {
        resultArea.setText("正在執行搜尋演算法...\n");
        try {
            // 指定C程式可執行檔的路徑。請確認檔案已在正確位置。
            ProcessBuilder pb = new ProcessBuilder("./search_algorithms");
            Process process = pb.start();
            
            // 讀取C程式的輸出
            BufferedReader reader = new BufferedReader(new InputStreamReader(process.getInputStream()));
            StringBuilder output = new StringBuilder();
            String line;
            while ((line = reader.readLine()) != null) {
                output.append(line).append("\n");
            }

            int exitCode = process.waitFor();
            if (exitCode == 0) {
                resultArea.setText("搜尋完成！\n\n--- 效能評估報告 ---\n" + output.toString());
            } else {
                resultArea.setText("執行C程式時發生錯誤，退出代碼: " + exitCode);
            }
        } catch (IOException | InterruptedException ex) {
            resultArea.setText("執行C程式時發生錯誤: " + ex.getMessage());
        }
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> {
            new SearchGUI().setVisible(true);
        });
    }
}
