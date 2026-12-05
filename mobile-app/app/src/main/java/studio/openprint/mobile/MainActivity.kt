package studio.openprint.mobile

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

private val Ink = Color(0xFF17211F)
private val Muted = Color(0xFF77827D)
private val Green = Color(0xFF39B982)
private val Canvas = Color(0xFFF4F6F3)
private val Card = Color.White

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent { MaterialTheme(colorScheme = lightColorScheme(primary = Green, background = Canvas)) { App() } }
    }
}

@Composable
fun App() {
    var tab by remember { mutableIntStateOf(0) }
    var selected by remember { mutableIntStateOf(0) }
    var actionMessage by remember { mutableStateOf("") }
    val names = listOf("X1 Carbon", "Prusa MK4", "Ender 3 V3")
    val progress = listOf(68, 32, 0)
    val status = listOf("Printing", "Printing", "Idle")
    Scaffold(
        containerColor = Canvas,
        bottomBar = {
            NavigationBar(containerColor = Color.White) {
                NavigationBarItem(selected = tab == 0, onClick = { tab = 0 }, icon = { Icon(Icons.Default.Dashboard, null) }, label = { Text("Overview") })
                NavigationBarItem(selected = tab == 1, onClick = { tab = 1 }, icon = { Icon(Icons.Default.Print, null) }, label = { Text("Printers") })
                NavigationBarItem(selected = tab == 2, onClick = { tab = 2 }, icon = { Icon(Icons.Default.Notifications, null) }, label = { Text("Activity") })
                NavigationBarItem(selected = tab == 3, onClick = { tab = 3 }, icon = { Icon(Icons.Default.Settings, null) }, label = { Text("Settings") })
            }
        }
    ) { padding ->
        LazyColumn(Modifier.fillMaxSize().padding(padding).padding(horizontal = 20.dp), verticalArrangement = Arrangement.spacedBy(16.dp)) {
            item {
                Spacer(Modifier.height(18.dp))
                Row(verticalAlignment = Alignment.CenterVertically) {
                    Box(Modifier.size(42.dp).background(Ink, RoundedCornerShape(13.dp)), contentAlignment = Alignment.Center) {
                        Icon(Icons.Default.ViewInAr, null, tint = Green, modifier = Modifier.size(25.dp))
                    }
                    Spacer(Modifier.width(11.dp))
                    Column(Modifier.weight(1f)) {
                        Text("OPEN PRINT STUDIO", fontSize = 11.sp, fontWeight = FontWeight.Bold, letterSpacing = 1.5.sp, color = Muted)
                        Text(listOf("Farm overview", "Your printers", "Activity", "Settings")[tab], fontSize = 24.sp, fontWeight = FontWeight.Bold, color = Ink)
                    }
                    IconButton(onClick = { actionMessage = "Demo mode · no printer connected" }) { Icon(Icons.Default.NotificationsNone, null, tint = Ink) }
                }
            }
            item {
                Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.spacedBy(10.dp)) {
                    StatCard("PRINTERS", "3", "2 active", Modifier.weight(1f))
                    StatCard("PRINTING", "2", "1 idle", Modifier.weight(1f))
                    StatCard("FARM", "Online", "Demo data", Modifier.weight(1f))
                }
            }
            item {
                Row(verticalAlignment = Alignment.CenterVertically) {
                    Text("Your farm", fontSize = 19.sp, fontWeight = FontWeight.Bold, color = Ink, modifier = Modifier.weight(1f))
                    Text("DEMO PREVIEW", color = Color(0xFF9A6A19), fontSize = 10.sp, fontWeight = FontWeight.Bold,
                        modifier = Modifier.background(Color(0xFFFFF0D7), CircleShape).padding(horizontal = 10.dp, vertical = 6.dp))
                }
            }
            items(3) { index ->
                PrinterCard(
                    name = names[index], state = status[index], progress = progress[index],
                    selected = selected == index,
                    onSelect = { selected = index },
                    onAction = { actionMessage = "Preview only — connect a printer to enable controls" }
                )
            }
            item {
                CardBlock {
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Icon(Icons.Default.Timeline, null, tint = Green)
                        Spacer(Modifier.width(8.dp))
                        Text("Recent activity", fontWeight = FontWeight.Bold, fontSize = 17.sp, color = Ink)
                    }
                    ActivityLine("Print started", "X1 Carbon · Benchy.gcode", "12 min ago", Icons.Default.PlayArrow)
                    ActivityLine("Print progress", "Prusa MK4 · Gear housing", "Live · 32%", Icons.Default.TrendingUp)
                    ActivityLine("Printer ready", "Ender 3 V3", "1 hour ago", Icons.Default.CheckCircle)
                }
            }
            item {
                Text("Built for your whole print farm.", color = Muted, fontSize = 12.sp, modifier = Modifier.padding(bottom = 18.dp))
            }
        }
    }
    if (actionMessage.isNotBlank()) {
        AlertDialog(onDismissRequest = { actionMessage = "" }, confirmButton = { TextButton(onClick = { actionMessage = "" }) { Text("Got it") } },
            title = { Text("Open Print Studio") }, text = { Text(actionMessage) })
    }
}

@Composable
fun StatCard(label: String, value: String, foot: String, modifier: Modifier = Modifier) {
    Card(modifier, colors = CardDefaults.cardColors(containerColor = Card), shape = RoundedCornerShape(18.dp)) {
        Column(Modifier.padding(12.dp)) {
            Text(label, color = Muted, fontSize = 9.sp, fontWeight = FontWeight.Bold, letterSpacing = .7.sp)
            Spacer(Modifier.height(7.dp))
            Text(value, color = Ink, fontWeight = FontWeight.Bold, fontSize = if (value == "Online") 17.sp else 24.sp)
            Text(foot, color = Muted, fontSize = 10.sp)
        }
    }
}

@Composable
fun CardBlock(content: @Composable ColumnScope.() -> Unit) {
    Card(colors = CardDefaults.cardColors(containerColor = Card), shape = RoundedCornerShape(20.dp)) {
        Column(Modifier.fillMaxWidth().padding(16.dp), verticalArrangement = Arrangement.spacedBy(13.dp), content = content)
    }
}

@Composable
fun PrinterCard(name: String, state: String, progress: Int, selected: Boolean, onSelect: () -> Unit, onAction: () -> Unit) {
    Card(colors = CardDefaults.cardColors(containerColor = Card), shape = RoundedCornerShape(20.dp), onClick = onSelect) {
        Column(Modifier.fillMaxWidth().padding(16.dp), verticalArrangement = Arrangement.spacedBy(12.dp)) {
            Row(verticalAlignment = Alignment.CenterVertically) {
                Box(Modifier.size(40.dp).background(Color(0xFFEAF6F0), RoundedCornerShape(12.dp)), contentAlignment = Alignment.Center) {
                    Icon(Icons.Default.Print, null, tint = Green)
                }
                Spacer(Modifier.width(11.dp))
                Column(Modifier.weight(1f)) {
                    Text(name, fontWeight = FontWeight.Bold, color = Ink, fontSize = 16.sp)
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Box(Modifier.size(7.dp).background(if (state == "Printing") Green else Muted, CircleShape))
                        Spacer(Modifier.width(5.dp))
                        Text(state, color = Muted, fontSize = 12.sp)
                    }
                }
                Icon(Icons.Default.ChevronRight, null, tint = Muted)
            }
            if (progress > 0) {
                Row(verticalAlignment = Alignment.CenterVertically) {
                    Text(if (name == "X1 Carbon") "Benchy.gcode" else "Gear housing", color = Ink, fontSize = 12.sp, modifier = Modifier.weight(1f))
                    Text("$progress%", color = Green, fontWeight = FontWeight.Bold, fontSize = 13.sp)
                }
                LinearProgressIndicator(progress = { progress / 100f }, modifier = Modifier.fillMaxWidth().height(7.dp), color = Green, trackColor = Color(0xFFE8EDE9))
            } else {
                Text("No active print", color = Muted, fontSize = 12.sp)
            }
            Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.spacedBy(9.dp)) {
                MiniMetric("NOZZLE", if (progress > 0) "220°C" else "25°C")
                MiniMetric("BED", if (progress > 0) "60°C" else "24°C")
                MiniMetric("LAYER", if (progress > 0) "142 / 210" else "—")
            }
            if (selected) {
                OutlinedButton(onClick = onAction, modifier = Modifier.fillMaxWidth(), shape = RoundedCornerShape(12.dp)) {
                    Icon(Icons.Default.Tune, null, modifier = Modifier.size(17.dp))
                    Spacer(Modifier.width(7.dp))
                    Text("Printer controls")
                }
            }
        }
    }
}

@Composable
fun MiniMetric(label: String, value: String) {
    Column(Modifier.weight(1f).background(Canvas, RoundedCornerShape(10.dp)).padding(9.dp)) {
        Text(label, color = Muted, fontSize = 9.sp, fontWeight = FontWeight.Bold)
        Text(value, color = Ink, fontSize = 12.sp, fontWeight = FontWeight.SemiBold)
    }
}

@Composable
fun ActivityLine(title: String, detail: String, time: String, icon: androidx.compose.ui.graphics.vector.ImageVector) {
    Row(verticalAlignment = Alignment.CenterVertically) {
        Box(Modifier.size(34.dp).background(Color(0xFFEAF6F0), CircleShape), contentAlignment = Alignment.Center) { Icon(icon, null, tint = Green, modifier = Modifier.size(18.dp)) }
        Spacer(Modifier.width(10.dp))
        Column(Modifier.weight(1f)) {
            Text(title, color = Ink, fontWeight = FontWeight.SemiBold, fontSize = 13.sp)
            Text(detail, color = Muted, fontSize = 11.sp)
        }
        Text(time, color = Muted, fontSize = 10.sp)
    }
}
