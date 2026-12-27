package example.control   // anpassen

import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.gestures.detectHorizontalDragGestures
import androidx.compose.foundation.gestures.detectTapGestures
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.selection.selectable
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.systemGestureExclusion
import androidx.compose.foundation.text.BasicText
import androidx.compose.foundation.text.TextAutoSize
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.material3.Typography
import androidx.compose.material3.darkColorScheme
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableFloatStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.rememberUpdatedState
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.draw.drawBehind
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.Shadow
import androidx.compose.ui.graphics.drawscope.DrawScope
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.graphics.lerp
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.semantics.CustomAccessibilityAction
import androidx.compose.ui.semantics.ProgressBarRangeInfo
import androidx.compose.ui.semantics.Role
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.customActions
import androidx.compose.ui.semantics.progressBarRangeInfo
import androidx.compose.ui.semantics.selected
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.semantics.setProgress
import androidx.compose.ui.semantics.stateDescription
import androidx.compose.ui.text.TextStyle
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlin.math.PI
import kotlin.math.atan2
import kotlin.math.cos
import kotlin.math.sin
import kotlinx.coroutines.delay

// Accent = ausgewählt oder eingeschaltet, Go = auslösen, Alert = Fehler oder Not-Aus.
// Sonst keine Farbe: Bunt sind nur die Daten.
object Ct {
    val Housing = Color(0xFF15171B)
    val Surface = Color(0xFF20242A)
    val Key = Color(0xFF2F343C)
    val Line = Color(0xFF363C45)
    val LineStrong = Color(0xFF4C5460)
    val Accent = Color(0xFFFFB21A)
    val AccentDim = Color(0xFF43330F)
    val OnAccent = Color(0xFF1A1203)
    val Go = Color(0xFF1B6B3A)
    val Ok = Color(0xFF46CF78)
    val Alert = Color(0xFFF25546)
    val AlertDim = Color(0xFF5E211C)
    val Text = Color(0xFFF1F2F4)
    val TextDim = Color(0xFFAAB1BC)
    val Muted = Color(0xFF757D89)
}

val KeyShape = RoundedCornerShape(6.dp)

/** Eigene Schrift: ControlTheme(FontFamily(Font(R.font.montserrat))) { … } */
@Composable
fun ControlTheme(font: FontFamily = FontFamily.SansSerif, content: @Composable () -> Unit) {
    // tnum: gleich breite Ziffern, damit laufende Werte nicht springen
    fun style(size: Int, line: Int) = TextStyle(fontFamily = font, fontSize = size.sp, lineHeight = line.sp, fontFeatureSettings = "tnum")
    MaterialTheme(
        colorScheme = darkColorScheme(
            primary = Ct.Accent, onPrimary = Ct.OnAccent, background = Ct.Housing, onBackground = Ct.Text,
            surface = Ct.Surface, onSurface = Ct.Text, onSurfaceVariant = Ct.TextDim, outline = Ct.LineStrong, error = Ct.Alert,
        ),
        typography = Typography(
            headlineMedium = style(26, 32), titleLarge = style(20, 26), titleMedium = style(17, 22),
            bodyLarge = style(16, 22), bodyMedium = style(14, 20), labelLarge = style(15, 20),
            labelMedium = style(12, 16), bodySmall = style(12, 16),
        ),
        content = content,
    )
}

/** Einzeiler, der bei großer Systemschrift kleiner wird statt abgeschnitten. */
@Composable
fun FitText(text: String, color: Color, style: TextStyle) = BasicText(
    text, style = style.copy(color = color, textAlign = TextAlign.Center), maxLines = 1, overflow = TextOverflow.Ellipsis,
    autoSize = TextAutoSize.StepBased(minFontSize = 9.sp, maxFontSize = style.fontSize, stepSize = .5.sp),
)

/**
 * Pulttaste. active = null: einfache Taste, true/false: Taste mit Lampe.
 * Not-Taste: color = Ct.AlertDim, activeColor = Ct.Alert. Hauptaktion: color = Ct.Accent.
 * lamp ist der vorgelesene Zustand, zum Beispiel "ein" oder "aus".
 */
@Composable
fun Key(
    text: String, onClick: () -> Unit, modifier: Modifier = Modifier,
    color: Color = Ct.Key, active: Boolean? = null, activeColor: Color = Ct.Accent, lamp: String = "",
    enabled: Boolean = true, height: Dp = 48.dp, style: TextStyle = MaterialTheme.typography.labelLarge,
) {
    val lit = active == true
    val bg = when { !enabled -> Ct.Surface; lit -> activeColor; else -> color }
    val ink = when { !enabled -> Ct.LineStrong; lit || bg == Ct.Accent -> Ct.OnAccent; else -> Ct.Text }
    Box(
        modifier.heightIn(min = height).clip(KeyShape).background(bg)
            .clickable(enabled = enabled, role = Role.Button, onClick = onClick)
            .semantics { if (lamp.isNotEmpty()) stateDescription = lamp }
            .padding(horizontal = 5.dp),
        Alignment.Center,
    ) { FitText(text, ink, style) }
}

/** Füllung hinter Schrift: 43 % der Farbe, helle Farben 30 %, sonst wird die Schrift unlesbar. */
fun fillOf(color: Color): Color {
    val brightness = .30f * color.red + .59f * color.green + .11f * color.blue
    return lerp(Ct.Surface, color, if (brightness > .55f) .30f else .43f)
}

/** Die Kachel ist das Gerät: Füllhöhe = Wert (0..100), Füllfarbe = echte Farbe. */
@Composable
fun ValueTile(
    number: Int, name: String, value: Int, color: Color, isSelected: Boolean, description: String,
    modifier: Modifier = Modifier, height: Dp = 84.dp, onClick: () -> Unit,
) {
    val fill = fillOf(color)
    val type = MaterialTheme.typography
    Box(
        modifier.height(height).clip(KeyShape)
            .drawBehind {
                drawRect(if (isSelected) Ct.AccentDim else Ct.Surface)
                if (value > 0) {
                    val top = size.height * (1 - value.coerceAtMost(100) / 100f)
                    drawRect(fill, Offset(0f, top), Size(size.width, size.height - top))
                    drawRect(color, Offset(0f, top), Size(size.width, 3.dp.toPx()))
                }
            }
            .border(if (isSelected) 3.dp else 1.dp, if (isSelected) Ct.Accent else Ct.Line, KeyShape)
            .clickable(onClick = onClick)
            .semantics(mergeDescendants = true) { contentDescription = description; selected = isSelected }
            .padding(horizontal = 8.dp, vertical = 5.dp)
    ) {
        Text("$number", style = type.titleLarge.copy(shadow = Shadow(Ct.Housing, blurRadius = 14f)), color = if (isSelected && value < 55) Ct.Accent else Ct.Text)
        Text(name, Modifier.padding(top = 27.dp), style = type.bodySmall, color = if (value > 0) Ct.Text else Ct.TextDim, maxLines = 1, overflow = TextOverflow.Ellipsis)
        Text("$value", Modifier.align(Alignment.BottomEnd), style = type.titleMedium, color = if (value > 0) Ct.Text else Ct.Muted)
    }
}

/** Waagerechter Fader, value 0..1. Hält nach dem Loslassen kurz den eigenen Wert, bis das Gerät ihn meldet. */
@Composable
fun Fader(label: String, value: Float, modifier: Modifier = Modifier, color: Color = Ct.Accent, onChange: (Float) -> Unit) {
    var own by remember { mutableStateOf<Float?>(null) }
    val change by rememberUpdatedState(onChange)
    val v = (own ?: value).coerceIn(0f, 1f)
    fun set(to: Float) { own = to.coerceIn(0f, 1f); change(to.coerceIn(0f, 1f)) }
    LaunchedEffect(own) { if (own != null) { delay(900); own = null } }
    Box(
        modifier.fillMaxWidth().height(56.dp).clip(KeyShape).background(Ct.Key)
            .semantics {
                contentDescription = label
                progressBarRangeInfo = ProgressBarRangeInfo(v, 0f..1f)
                setProgress { set(it); true }
            }
            .pointerInput(Unit) { detectTapGestures { set(it.x / size.width) } }
            .pointerInput(Unit) { detectHorizontalDragGestures { p, _ -> p.consume(); set(p.position.x / size.width) } }
            .drawBehind {
                drawRect(lerp(Ct.Key, color, .6f), size = Size(size.width * v, size.height))
                val w = 6.dp.toPx()
                val x = (size.width - w) * v
                drawRect(Ct.Housing, Offset(x - 2.dp.toPx(), 0f), Size(w + 4.dp.toPx(), size.height))
                drawRect(Ct.Text, Offset(x, 0f), Size(w, size.height))
            }
    )
}

/** Ziel in der Navigation. side = true: Leiste am linken Rand (breite Schirme), sonst unten. */
@Composable
fun NavItem(text: String, active: Boolean, modifier: Modifier = Modifier, side: Boolean = false, onClick: () -> Unit, icon: DrawScope.(Color) -> Unit) {
    val ink = if (active) Ct.Accent else Ct.TextDim
    Column(
        modifier.background(if (active) Ct.Key else Ct.Surface)
            .drawBehind {
                val w = 3.dp.toPx()
                if (active) drawRect(Ct.Accent, size = if (side) Size(w, size.height) else Size(size.width, w))
            }
            .selectable(active, role = Role.Tab, onClick = onClick),
        Arrangement.spacedBy(5.dp, Alignment.CenterVertically), Alignment.CenterHorizontally,
    ) {
        Box(Modifier.size(24.dp).drawBehind { icon(ink) })
        FitText(text, if (active) Ct.Text else Ct.TextDim, MaterialTheme.typography.labelMedium)
    }
}

private const val NOTCH = 15f   // Grad je Raste

/** Winkelunterschied auf dem kürzesten Weg, auch über die Nahtstelle bei 180° hinweg. */
fun turn(from: Float, to: Float): Float = ((to - from + 540f) % 360f) - 180f

/**
 * Endlosrad: Daumen auflegen und kreisen, im Uhrzeigersinn ist plus.
 * Folgt nur dem eigenen Finger, mehrere Räder lassen sich gleichzeitig drehen.
 * stepsPerTurn legt das Tempo fest, plus und minus sind die Ansagen für die Sprachausgabe.
 */
@Composable
fun Wheel(name: String, size: Dp, stepsPerTurn: Int, plus: String, minus: String, enabled: Boolean = true, onStep: (Int) -> Unit) {
    var angle by remember { mutableFloatStateOf(-90f) }
    var held by remember { mutableStateOf(false) }
    val step by rememberUpdatedState(onStep)
    val stepAngle by rememberUpdatedState(360f / stepsPerTurn)
    val haptic = LocalHapticFeedback.current
    Box(
        Modifier.size(size)
            .systemGestureExclusion()   // sonst löst der Daumen am Rand die Zurück-Geste aus
            .semantics {
                contentDescription = name
                if (enabled) customActions = listOf(
                    CustomAccessibilityAction(plus) { step(1); true },
                    CustomAccessibilityAction(minus) { step(-1); true },
                )
            }
            .pointerInput(enabled) {
                if (!enabled) return@pointerInput
                val middle = Offset(this.size.width / 2f, this.size.height / 2f)
                val dead = this.size.width * .1f   // nahe der Mitte springt der Winkel
                fun direction(p: Offset) = (p - middle).let { if (it.getDistance() < dead) null else atan2(it.y, it.x) * 180f / PI.toFloat() }
                awaitEachGesture {
                    val down = awaitFirstDown(requireUnconsumed = false)
                    down.consume()
                    held = true
                    try {
                        var last = direction(down.position)
                        var rest = 0f
                        var notch = 0f
                        while (true) {
                            val change = awaitPointerEvent().changes.firstOrNull { it.id == down.id } ?: break
                            if (!change.pressed) break
                            change.consume()
                            val now = direction(change.position)
                            if (now != null && last != null) {
                                val d = turn(last, now)
                                angle = (angle + d) % 360f
                                rest += d
                                notch += d
                                val n = (rest / stepAngle).toInt()
                                if (n != 0) { rest -= n * stepAngle; step(n) }
                                if (notch >= NOTCH || notch <= -NOTCH) { notch %= NOTCH; haptic.performHapticFeedback(HapticFeedbackType.SegmentFrequentTick) }
                            }
                            last = now
                        }
                    } finally { held = false }
                }
            }
            .drawBehind {
                val r = this.size.minDimension / 2 - 2.dp.toPx()
                fun at(deg: Float, radius: Float) = (deg * PI.toFloat() / 180f).let { center + Offset(cos(it), sin(it)) * radius }
                drawCircle(if (enabled) Ct.Key else Ct.Surface, r)
                drawCircle(if (held) Ct.Accent else Ct.LineStrong, r, style = Stroke((if (held) 3 else 1).dp.toPx()))
                for (i in 0 until 24) drawLine(if (enabled) Ct.TextDim else Ct.Line, at(angle + i * NOTCH, r * .97f), at(angle + i * NOTCH, r * .89f), 2.dp.toPx())
                drawCircle(Ct.Housing, r * .42f)
                drawCircle(Ct.Housing, r * .17f, at(angle, r * .66f))
                drawCircle(if (enabled) Ct.Accent else Ct.Line, r * .17f, at(angle, r * .66f), style = Stroke(2.dp.toPx()))
            },
        Alignment.Center,
    ) { Text(name, style = MaterialTheme.typography.titleLarge, color = if (enabled) Ct.Text else Ct.TextDim) }
}
