package com.shard.launcher

import android.app.Activity
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.os.Bundle
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.TextView
import android.widget.Toast
import org.json.JSONObject
import java.net.HttpURLConnection
import java.net.URL

class MainActivity : Activity() {

    private val providers = listOf("Local", "Ely.by", "Microsoft")
    private var providerIndex = 0

    private val ramPresets = listOf(2, 3, 4, 5, 6, 7, 8, 9, 12, 16)
    private var ramIndex = 2 // 4 GB default

    private var performanceMode = true

    private var versions = mutableListOf<String>()
    private var versionIndex = 0
    private var loadingVersions = false

    private fun roundedBox(fillHex: String, strokeHex: String, radiusPx: Float): GradientDrawable {
        return GradientDrawable().apply {
            setColor(Color.parseColor(fillHex))
            setStroke(2, Color.parseColor(strokeHex))
            cornerRadius = radiusPx
        }
    }

    private fun fetchVersions(versionBtn: Button, statusText: TextView) {
        if (loadingVersions) return
        loadingVersions = true
        versionBtn.text = "Version: Loading..."
        statusText.text = "Connecting to Mojang..."

        Thread {
            try {
                val url = URL("https://launchermeta.mojang.com/mc/game/version_manifest_v2.json")
                val conn = (url.openConnection() as HttpURLConnection).apply {
                    connectTimeout = 8000
                    readTimeout = 8000
                    setRequestProperty("User-Agent", "ShardLauncher/0.1")
                }
                val body = conn.inputStream.bufferedReader().use { it.readText() }
                conn.disconnect()

                val json = JSONObject(body)
                val latest = json.getJSONObject("latest").getString("release")
                val arr = json.getJSONArray("versions")
                val releases = mutableListOf<String>()

                for (i in 0 until arr.length()) {
                    val item = arr.getJSONObject(i)
                    if (item.getString("type") == "release") {
                        releases.add(item.getString("id"))
                        if (releases.size >= 15) break
                    }
                }

                runOnUiThread {
                    loadingVersions = false
                    versions = releases
                    versionIndex = 0
                    val chosen = versions.firstOrNull() ?: latest
                    versionBtn.text = "Version: $chosen"
                    statusText.text = "Latest release: $latest (${versions.size} loaded)"
                }
            } catch (e: Exception) {
                runOnUiThread {
                    loadingVersions = false
                    versionBtn.text = "Version: Offline (tap to retry)"
                    statusText.text = "Could not reach Mojang"
                }
            }
        }.start()
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val root = ScrollView(this).apply {
            setBackgroundColor(Color.parseColor("#0D0D0D"))
            isFillViewport = true
        }

        val container = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(48, 72, 48, 64)
            gravity = Gravity.CENTER_HORIZONTAL
        }

        val title = TextView(this).apply {
            text = "SHARD LAUNCHER"
            textSize = 26f
            setTextColor(Color.WHITE)
            typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER
        }

        val subtitle = TextView(this).apply {
            text = "Shard Client • Minecraft Java Edition"
            textSize = 13f
            setTextColor(Color.parseColor("#A0A0A0"))
            gravity = Gravity.CENTER
            setPadding(0, 8, 0, 12)
        }

        val statusText = TextView(this).apply {
            text = "Loading Mojang versions..."
            textSize = 12f
            setTextColor(Color.parseColor("#888888"))
            gravity = Gravity.CENTER
            setPadding(0, 0, 0, 36)
        }

        val versionBtn = Button(this).apply {
            text = "Version: Loading..."
            setTextColor(Color.WHITE)
            background = roundedBox("#1A1A1A", "#333333", 20f)
            isAllCaps = false
            setPadding(32, 28, 32, 28)
        }

        versionBtn.setOnClickListener {
            if (versions.isEmpty()) {
                fetchVersions(versionBtn, statusText)
            } else {
                versionIndex = (versionIndex + 1) % versions.size
                versionBtn.text = "Version: ${versions[versionIndex]}"
            }
        }

        val providerBtn = Button(this).apply {
            text = "Account: ${providers[providerIndex]}"
            setTextColor(Color.WHITE)
            background = roundedBox("#1A1A1A", "#333333", 20f)
            isAllCaps = false
            setPadding(32, 28, 32, 28)
            setOnClickListener {
                providerIndex = (providerIndex + 1) % providers.size
                text = "Account: ${providers[providerIndex]}"
            }
        }

        val powerBtn = Button(this).apply {
            text = "Mode: Performance"
            setTextColor(Color.WHITE)
            background = roundedBox("#1A1A1A", "#333333", 20f)
            isAllCaps = false
            setPadding(32, 28, 32, 28)
            setOnClickListener {
                performanceMode = !performanceMode
                text = if (performanceMode) "Mode: Performance" else "Mode: Battery"
            }
        }

        val ramBtn = Button(this).apply {
            text = "RAM: ${ramPresets[ramIndex]} GB"
            setTextColor(Color.WHITE)
            background = roundedBox("#1A1A1A", "#333333", 20f)
            isAllCaps = false
            setPadding(32, 28, 32, 28)
            setOnClickListener {
                ramIndex = (ramIndex + 1) % ramPresets.size
                text = "RAM: ${ramPresets[ramIndex]} GB"
            }
        }

        val playBtn = Button(this).apply {
            text = "PLAY"
            textSize = 18f
            typeface = Typeface.DEFAULT_BOLD
            setTextColor(Color.parseColor("#0D0D0D"))
            background = roundedBox("#FFFFFF", "#FFFFFF", 24f)
            setPadding(32, 34, 32, 34)
            setOnClickListener {
                val mode = if (performanceMode) "Performance" else "Battery"
                val ver = versions.getOrNull(versionIndex) ?: "not loaded"
                val msg = "Shard Client $ver • ${providers[providerIndex]} • ${ramPresets[ramIndex]} GB • $mode"
                Toast.makeText(this@MainActivity, msg, Toast.LENGTH_LONG).show()
            }
        }

        fun spacer(heightPx: Int) = TextView(this).apply { height = heightPx }

        val fullWidth = LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT,
            LinearLayout.LayoutParams.WRAP_CONTENT
        )

        container.addView(title, fullWidth)
        container.addView(subtitle, fullWidth)
        container.addView(statusText, fullWidth)
        container.addView(versionBtn, fullWidth)
        container.addView(spacer(24))
        container.addView(providerBtn, fullWidth)
        container.addView(spacer(24))
        container.addView(powerBtn, fullWidth)
        container.addView(spacer(24))
        container.addView(ramBtn, fullWidth)
        container.addView(spacer(48))
        container.addView(playBtn, fullWidth)

        root.addView(container)
        setContentView(root)

        fetchVersions(versionBtn, statusText)
    }
}
