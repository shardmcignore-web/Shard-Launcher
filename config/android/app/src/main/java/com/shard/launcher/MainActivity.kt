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

class MainActivity : Activity() {

    private var selectedAuth = "Microsoft"
    private var selectedMode = "Performance Mode"
    private var selectedRamGb = 6
    private val ramPresets = listOf(2, 3, 4, 5, 6, 7, 8, 9, 12, 16)

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val bg = Color.parseColor("#0D0D0D")
        val surface = Color.parseColor("#1A1A1A")
        val white = Color.parseColor("#FFFFFF")
        val muted = Color.parseColor("#9E9E9E")

        val scroll = ScrollView(this).apply { setBackgroundColor(bg) }
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(48, 72, 48, 72)
        }

        val title = TextView(this).apply {
            text = "SHARD LAUNCHER"
            textSize = 26f
            setTextColor(white)
            typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER
        }
        val subtitle = TextView(this).apply {
            text = "Shard Client v0.1 • Black & White"
            textSize = 13f
            setTextColor(muted)
            gravity = Gravity.CENTER
            setPadding(0, 8, 0, 40)
        }

        val status = TextView(this).apply {
            text = "Account: $selectedAuth  •  $selectedRamGb GB  •  $selectedMode"
            textSize = 13f
            setTextColor(white)
            gravity = Gravity.CENTER
            setPadding(24, 24, 24, 24)
            background = GradientDrawable().apply {
                setColor(surface)
                cornerRadius = 18f
                setStroke(2, Color.parseColor("#444444"))
            }
        }

        fun refreshStatus() {
            status.text = "Account: $selectedAuth  •  $selectedRamGb GB  •  $selectedMode"
        }

        fun makeButton(label: String, solid: Boolean = false, onClick: () -> Unit): Button {
            return Button(this).apply {
                text = label
                isAllCaps = false
                setTextColor(if (solid) Color.BLACK else white)
                background = GradientDrawable().apply {
                    setColor(if (solid) white else surface)
                    cornerRadius = 18f
                    setStroke(2, white)
                }
                val lp = LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                ).apply { setMargins(0, 14, 0, 0) }
                layoutParams = lp
                setOnClickListener { onClick() }
            }
        }

        root.addView(title)
        root.addView(subtitle)
        root.addView(status)

        root.addView(makeButton("Switch Login (Microsoft / Ely.by / Local)") {
            selectedAuth = when (selectedAuth) {
                "Microsoft" -> "Ely.by"
                "Ely.by" -> "Local"
                else -> "Microsoft"
            }
            refreshStatus()
        })

        root.addView(makeButton("Toggle Power Mode (Performance / Battery)") {
            selectedMode = if (selectedMode == "Performance Mode") "Battery Mode" else "Performance Mode"
            refreshStatus()
        })

        root.addView(makeButton("Cycle RAM Preset (2–16 GB)") {
            val next = (ramPresets.indexOf(selectedRamGb) + 1) % ramPresets.size
            selectedRamGb = ramPresets[next]
            refreshStatus()
        })

        root.addView(makeButton("▶  PLAY SHARD CLIENT", solid = true) {
            Toast.makeText(
                this,
                "Launching Shard Client ($selectedAuth, $selectedRamGb GB, $selectedMode)",
                Toast.LENGTH_SHORT
            ).show()
        })

        scroll.addView(root)
        setContentView(scroll)
    }
}
