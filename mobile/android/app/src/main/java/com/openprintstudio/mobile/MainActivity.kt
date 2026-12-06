package com.openprintstudio.mobile

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.NotificationsNone
import androidx.compose.material.icons.filled.Dashboard
import androidx.compose.material.icons.filled.FolderOpen
import androidx.compose.material.icons.filled.Print
import androidx.compose.material3.Card
import androidx.compose.material3.CardDefaults
import androidx.compose.material3.Icon
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.NavigationBar
import androidx.compose.material3.NavigationBarItem
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

private val Orange = Color(0xFFFF7A1A)
private val Background = Color(0xFF111111)
private val Panel = Color(0xFF202020)
private val Muted = Color(0xFFAAAAAA)

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent { OpenPrintStudioApp() }
    }
}

private enum class Destination(val label: String, val icon: ImageVector) {
    FARM("Farm", Icons.Filled.Dashboard),
    PRINTERS("Printers", Icons.Filled.Print),
    FILES("Files", Icons.Filled.FolderOpen),
    ALERTS("Alerts", Icons.Filled.NotificationsNone)
}

private data class Printer(val name: String, val model: String)

private val printers = listOf(
    Printer("Printer 1", "Creality K1 Max"),
    Printer("Printer 2", "RatRig V-Core 4.1 Hybrid"),
    Printer("Printer 3", "Bambu Lab H2D"),
    Printer("Printer 4", "Bambu Lab X1 Carbon")
)

@Composable
private fun OpenPrintStudioApp() {
    var destination by rememberSaveable { mutableStateOf(Destination.FARM.name) }
    MaterialTheme {
        Scaffold(
            containerColor = Background,
            topBar = {
                Column(Modifier.fillMaxWidth().background(Background).padding(horizontal = 20.dp, vertical = 18.dp)) {
                    Text("OPEN PRINT STUDIO", color = Color.White, fontSize = 17.sp, fontWeight = FontWeight.Bold)
                    Text("Mobile companion", color = Orange, fontSize = 12.sp)
                }
            },
            bottomBar = {
                NavigationBar(containerColor = Panel, contentColor = Color.White) {
                    Destination.entries.forEach { item ->
                        NavigationBarItem(
                            selected = destination == item.name,
                            onClick = { destination = item.name },
                            icon = { Icon(item.icon, contentDescription = item.label) },
                            label = { Text(item.label) }
                        )
                    }
                }
            }
        ) { padding ->
            Surface(Modifier.fillMaxSize().padding(padding), color = Background) {
                when (Destination.valueOf(destination)) {
                    Destination.FARM -> FarmScreen()
                    Destination.PRINTERS -> PrintersScreen()
                    Destination.FILES -> EmptyScreen("Print files", "Files will appear here when the desktop Hub is paired.")
                    Destination.ALERTS -> EmptyScreen("Notifications", "Printer alerts will appear here after a secure Hub connection is available.")
                }
            }
        }
    }
}

@Composable
private fun FarmScreen() {
    LazyColumn(
        modifier = Modifier.fillMaxSize().padding(horizontal = 18.dp),
        verticalArrangement = Arrangement.spacedBy(12.dp)
    ) {
        item {
            Spacer(Modifier.height(4.dp))
            Text("Your printer farm", color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
            Text("One view of every machine", color = Muted)
            Spacer(Modifier.height(8.dp))
            Card(colors = CardDefaults.cardColors(containerColor = Panel), shape = RoundedCornerShape(16.dp)) {
                Column(Modifier.padding(16.dp)) {
                    Text("DESKTOP HUB", color = Orange, fontSize = 11.sp, fontWeight = FontWeight.Bold)
                    Text("Not paired", color = Color.White, fontSize = 20.sp, fontWeight = FontWeight.SemiBold)
                    Text("Connect to Open Print Studio on your PC to see live printer status.", color = Muted)
                }
            }
            Text("YOUR PRINTERS", color = Muted, fontSize = 11.sp, fontWeight = FontWeight.Bold)
        }
        items(printers) { printer -> PrinterCard(printer) }
        item {
            Text("No live data is shown until this phone is securely paired with your desktop Hub.", color = Muted, fontSize = 12.sp, modifier = Modifier.padding(vertical = 10.dp))
        }
    }
}

@Composable
private fun PrintersScreen() {
    LazyColumn(Modifier.fillMaxSize().padding(horizontal = 18.dp), verticalArrangement = Arrangement.spacedBy(12.dp)) {
        item {
            Spacer(Modifier.height(4.dp))
            Text("Printers", color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
            Text("Configured machines", color = Muted)
        }
        items(printers) { PrinterCard(it) }
    }
}

@Composable
private fun PrinterCard(printer: Printer) {
    Card(
        modifier = Modifier.fillMaxWidth(),
        colors = CardDefaults.cardColors(containerColor = Panel),
        shape = RoundedCornerShape(16.dp)
    ) {
        Row(
            modifier = Modifier.padding(16.dp).fillMaxWidth(),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.SpaceBetween
        ) {
            Column(Modifier.weight(1f)) {
                Text(printer.name, color = Orange, fontSize = 11.sp, fontWeight = FontWeight.Bold)
                Text(printer.model, color = Color.White, fontWeight = FontWeight.SemiBold, fontSize = 16.sp)
                Text("Not paired · No live status", color = Muted, fontSize = 12.sp)
            }
            Text("—", color = Muted, fontSize = 24.sp)
        }
    }
}

@Composable
private fun EmptyScreen(title: String, message: String) {
    Column(Modifier.fillMaxSize().padding(22.dp), verticalArrangement = Arrangement.spacedBy(8.dp)) {
        Text(title, color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
        Text(message, color = Muted)
    }
}
